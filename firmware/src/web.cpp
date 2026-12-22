// Webserver: eigen webpagina, live-verbinding (WebSocket) en REST-API
#include "loribus.h"
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include <Update.h>
#include <WiFi.h>
#include "web_assets.h"

static AsyncWebServer server(80);
static AsyncWebSocket ws("/ws");
static String lastRead = "{}";          // laatste losse leesvraag (expert: Lezen)
static volatile bool readPending = false;

void historyFlush();

// ------------------------------------------------------------------ hulpfuncties
static bool authOk(AsyncWebServerRequest *r) {
  if (cfg.webPass.isEmpty()) return true;
  if (r->authenticate(cfg.webUser.length() ? cfg.webUser.c_str() : "admin", cfg.webPass.c_str())) return true;
  r->requestAuthentication("Loribus");
  return false;
}

static void sendJson(AsyncWebServerRequest *r, int code, const String &s) {
  AsyncWebServerResponse *res = r->beginResponse(code, "application/json", s);
  res->addHeader("Cache-Control", "no-store");
  r->send(res);
}

static void sendErr(AsyncWebServerRequest *r, int code, const String &msg) {
  JsonDocument d;
  d["ok"] = false;
  d["error"] = msg;
  String s;
  serializeJson(d, s);
  sendJson(r, code, s);
}

static void sendOk(AsyncWebServerRequest *r, const char *msg = nullptr) {
  sendJson(r, 200, msg ? String("{\"ok\":true,\"msg\":\"") + msg + "\"}" : String("{\"ok\":true}"));
}

static void asset(AsyncWebServerRequest *r, const char *mime, const uint8_t *data, size_t len) {
  AsyncWebServerResponse *res = r->beginResponse(200, mime, data, len);
  res->addHeader("Content-Encoding", "gzip");
  res->addHeader("Cache-Control", "no-cache");
  r->send(res);
}

// POST met JSON-body: body wordt verzameld en daarna aan fn gegeven
using BodyFn = void (*)(AsyncWebServerRequest *, JsonDocument &);
static void onPostJson(const char *path, BodyFn fn) {
  server.on(
      path, HTTP_POST,
      [fn](AsyncWebServerRequest *r) {
        if (!authOk(r)) return;
        String *body = (String *) r->_tempObject;
        JsonDocument d;
        if (body && body->length() && deserializeJson(d, *body)) { sendErr(r, 400, "Ongeldige JSON"); }
        else fn(r, d);
        if (body) { delete body; r->_tempObject = nullptr; }
      },
      nullptr,
      [](AsyncWebServerRequest *r, uint8_t *data, size_t len, size_t index, size_t total) {
        if (total > 8192) return;
        if (index == 0) r->_tempObject = new String();
        String *b = (String *) r->_tempObject;
        if (b) b->concat((const char *) data, len);
      });
}

static void readResult(uint32_t code, bool ok, const uint8_t *d, uint8_t n, uint8_t exc) {
  JsonDocument doc;
  char c[8];
  snprintf(c, sizeof c, "%06lX", (unsigned long) code);
  doc["type"] = "read";
  doc["code"] = c;
  doc["ok"] = ok;
  doc["raw"] = ok ? fmtHex(d, n) : String("");
  doc["n"] = n;
  doc["exc"] = exc;
  if (ok && n >= 2) {
    doc["u16"] = (uint16_t) ((d[0] << 8) | d[1]);
    doc["s16"] = (int16_t) ((d[0] << 8) | d[1]);
  }
  if (ok && n >= 1) doc["b0"] = d[0];
  lastRead = "";
  serializeJson(doc, lastRead);
  readPending = false;
  ws.textAll(lastRead);
  logf('I', "register", "%s -> %s", c, ok ? fmtHex(d, n).c_str() : (exc ? "foutcode" : "geen antwoord"));
}

static String daysCsv() {
  String s = "datum;warmte_cv_kWh;warmte_tapwater_kWh;warmte_totaal_kWh;elektrisch_kWh;elektrisch_geschat;cop_dag;buiten_gem;buiten_min;buiten_max;aanvoer_gem;tapwater_gem;compressorstarts;compressor_uren;tapwater_uren;onvolledig\n";
  File f = LittleFS.open("/days.bin", "r");
  if (!f) return s;
  s.reserve(f.size() / sizeof(DayRec) * 110 + 200);
  DayRec r;
  auto num = [](float v, int dec) { if (isnan(v)) return String(""); String x(v, dec); x.replace('.', ','); return x; };
  while (f.read((uint8_t *) &r, sizeof r) == sizeof r) {
    char date[16];
    snprintf(date, sizeof date, "%04lu-%02lu-%02lu", (unsigned long) (r.ymd / 10000), (unsigned long) (r.ymd / 100 % 100), (unsigned long) (r.ymd % 100));
    float tot = r.heatCv + r.heatSww;
    s += date; s += ';';
    s += num(r.heatCv, 2); s += ';';
    s += num(r.heatSww, 2); s += ';';
    s += num(tot, 2); s += ';';
    s += r.elec > 0 ? num(r.elec, 2) : String(""); s += ';';
    s += r.elec > 0 ? ((r.flags & 2) ? "ja" : "nee") : ""; s += ';';
    s += r.elec > 0.2f ? num(tot / r.elec, 2) : String(""); s += ';';
    s += num(r.tOutAvg, 1); s += ';';
    s += num(r.tOutMin, 1); s += ';';
    s += num(r.tOutMax, 1); s += ';';
    s += num(r.tSupAvg, 1); s += ';';
    s += num(r.tDhwAvg, 1); s += ';';
    s += String(r.starts); s += ';';
    s += num(r.compMin / 60.0f, 1); s += ';';
    s += num(r.swwMin / 60.0f, 1); s += ';';
    s += (r.flags & 1) ? "ja" : "nee";
    s += '\n';
  }
  f.close();
  return s;
}

static String recentCsv() {
  String s = "tijd;aanvoer;retour;tapwater;buiten;aanvoerdoel;debiet;thermisch_W;elektrisch_W;fase;compressor_stap\n";
  if (!recent) return s;
  s.reserve(recentCount * 80 + 200);
  size_t start = (recentHead + RECENT_N - recentCount) % RECENT_N;
  auto t10 = [](int16_t v) { if (v == INT16_MIN) return String(""); String x(v / 10.0f, 1); x.replace('.', ','); return x; };
  for (size_t i = 0; i < recentCount; i++) {
    const Sample &m = recent[(start + i) % RECENT_N];
    time_t t = m.t;
    struct tm tm;
    localtime_r(&t, &tm);
    char ts[20];
    strftime(ts, sizeof ts, "%Y-%m-%d %H:%M", &tm);
    s += ts; s += ';';
    s += t10(m.sup); s += ';'; s += t10(m.ret); s += ';'; s += t10(m.dhw); s += ';';
    s += t10(m.out); s += ';'; s += t10(m.target); s += ';';
    if (m.flow != 0xFFFF) { String x(m.flow / 10.0f, 1); x.replace('.', ','); s += x; }
    s += ';';
    if (m.pTh != INT16_MIN) s += String(m.pTh);
    s += ';';
    if (m.pEl >= 0) s += String(m.pEl);
    s += ';'; s += String(m.fase); s += ';'; s += String(m.stap); s += '\n';
  }
  return s;
}

static void onWs(AsyncWebSocket *, AsyncWebSocketClient *c, AwsEventType t, void *, uint8_t *, size_t) {
  if (t == WS_EVT_CONNECT) {
    c->text(stateJson());
    JsonDocument d;
    d["type"] = "log";
    d["lines"] = logDump();
    String s;
    serializeJson(d, s);
    c->text(s);
  }
}

static void logToWs(const char *line) {
  if (!ws.count()) return;
  JsonDocument d;
  d["type"] = "logline";
  d["line"] = line;
  String s;
  serializeJson(d, s);
  ws.textAll(s);
}

void wsBroadcast(const String &s) {
  if (ws.count()) ws.textAll(s);
}

// ------------------------------------------------------------------ routes
std::atomic<bool> otaActive{false};
volatile uint32_t otaLastData = 0;
static bool updOk = false;
static String updErr;
void webBegin() {
  ws.onEvent(onWs);
  server.addHandler(&ws);
  logHook = logToWs;

  server.on("/", HTTP_GET, [](AsyncWebServerRequest *r) { if (authOk(r)) asset(r, "text/html", INDEX_HTML_GZ, INDEX_HTML_GZ_LEN); });
  server.on("/app.js", HTTP_GET, [](AsyncWebServerRequest *r) { if (authOk(r)) asset(r, "application/javascript", APP_JS_GZ, APP_JS_GZ_LEN); });
  server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *r) { if (authOk(r)) asset(r, "text/css", STYLE_CSS_GZ, STYLE_CSS_GZ_LEN); });
  // app-installatie (PWA): manifest, iconen en service worker zonder wachtwoord (bevatten geen gegevens)
  server.on("/manifest.webmanifest", HTTP_GET, [](AsyncWebServerRequest *r) { asset(r, "application/manifest+json", MANIFEST_GZ, MANIFEST_GZ_LEN); });
  server.on("/sw.js", HTTP_GET, [](AsyncWebServerRequest *r) { asset(r, "application/javascript", SW_JS_GZ, SW_JS_GZ_LEN); });
  server.on("/icon-192.png", HTTP_GET, [](AsyncWebServerRequest *r) { asset(r, "image/png", ICON192_GZ, ICON192_GZ_LEN); });
  server.on("/icon-512.png", HTTP_GET, [](AsyncWebServerRequest *r) { asset(r, "image/png", ICON512_GZ, ICON512_GZ_LEN); });
  server.on("/icon-mask.png", HTTP_GET, [](AsyncWebServerRequest *r) { asset(r, "image/png", ICONMASK_GZ, ICONMASK_GZ_LEN); });
  server.on("/apple-touch-icon.png", HTTP_GET, [](AsyncWebServerRequest *r) { asset(r, "image/png", APPLEICON_GZ, APPLEICON_GZ_LEN); });
  server.on("/log_en.json", HTTP_GET, [](AsyncWebServerRequest *r) { if (authOk(r)) asset(r, "application/json", LOG_EN_GZ, LOG_EN_GZ_LEN); });   // 1.18.19
  server.on("/storingen.json", HTTP_GET, [](AsyncWebServerRequest *r) { if (authOk(r)) asset(r, "application/json", STORINGEN_GZ, STORINGEN_GZ_LEN); });   // 1.18.15

  server.on("/api/v1/slim", HTTP_GET, [](AsyncWebServerRequest *r) { if (!authOk(r)) return; String s; bsSlimJson(s); sendJson(r, 200, s); });
  server.on("/api/v1/state", HTTP_GET, [](AsyncWebServerRequest *r) { if (authOk(r)) sendJson(r, 200, stateJson()); });

  server.on("/api/v1/registers", HTTP_GET, [](AsyncWebServerRequest *r) {
    if (!authOk(r)) return;
    JsonDocument d;
    JsonArray a = d.to<JsonArray>();
    uint32_t now = millis();
    for (size_t i = 0; i < NREGS; i++) {
      JsonObject o = a.add<JsonObject>();
      char c[8];
      snprintf(c, sizeof c, "%06lX", (unsigned long) REGS[i].code);
      o["key"] = REGS[i].key;
      o["naam"] = REGS[i].naam;
      o["code"] = c;
      o["unit"] = REGS[i].unit;
      o["every"] = REGS[i].every;
      o["zeker"] = REGS[i].zeker;
      float v = rv(REGS[i].key);
      if (isnan(v)) o["v"] = nullptr; else o["v"] = v;
      o["raw"] = regVals[i].okAt ? fmtHex(regVals[i].raw, regVals[i].len) : String("");
      o["age"] = regVals[i].okAt ? (int) ((now - regVals[i].okAt) / 1000) : -1;
      o["ok"] = regVals[i].ok;
      o["fail"] = regVals[i].fail;
    }
    String s;
    serializeJson(d, s);
    sendJson(r, 200, s);
  });

  server.on("/api/v1/history/days", HTTP_GET, [](AsyncWebServerRequest *r) {
    if (!authOk(r)) return;
    if (!LittleFS.exists("/days.bin")) { r->send(200, "application/octet-stream", ""); return; }
    r->send(LittleFS, "/days.bin", "application/octet-stream");
  });
  server.on("/api/v1/history/days.csv", HTTP_GET, [](AsyncWebServerRequest *r) {
    if (!authOk(r)) return;
    AsyncWebServerResponse *res = r->beginResponse(200, "text/csv; charset=utf-8", daysCsv());
    res->addHeader("Content-Disposition", "attachment; filename=\"loribus_dagtotalen.csv\"");
    r->send(res);
  });
  server.on("/api/v1/history/today", HTTP_GET, [](AsyncWebServerRequest *r) { if (authOk(r)) sendJson(r, 200, todayJson()); });
  server.on("/api/v1/history/recent", HTTP_GET, [](AsyncWebServerRequest *r) {
    if (!authOk(r)) return;
    size_t total = recent ? recentCount * sizeof(Sample) : 0;
    size_t start = (recentHead + RECENT_N - recentCount) % RECENT_N;
    AsyncWebServerResponse *res = r->beginResponse("application/octet-stream", total,
        [start](uint8_t *buf, size_t maxLen, size_t index) -> size_t {
          size_t total = recentCount * sizeof(Sample);
          if (index >= total) return 0;
          size_t n = min(maxLen, total - index);
          for (size_t k = 0; k < n; k++) {
            size_t pos = index + k;
            size_t rec = (start + pos / sizeof(Sample)) % RECENT_N;
            buf[k] = ((const uint8_t *) &recent[rec])[pos % sizeof(Sample)];
          }
          return n;
        });
    res->addHeader("Cache-Control", "no-store");
    r->send(res);
  });
  server.on("/api/v1/history/recent.csv", HTTP_GET, [](AsyncWebServerRequest *r) {
    if (!authOk(r)) return;
    AsyncWebServerResponse *res = r->beginResponse(200, "text/csv; charset=utf-8", recentCsv());
    res->addHeader("Content-Disposition", "attachment; filename=\"loribus_5min.csv\"");
    r->send(res);
  });

  // volglijst-trend: kop (268 bytes, head = 0, count = aantal rijen) + rijen van 72 bytes in tijdsvolgorde
  server.on("/api/v1/watchtrend", HTTP_GET, [](AsyncWebServerRequest *r) {
    if (!authOk(r)) return;
    uint32_t h = r->hasParam("h") ? (uint32_t) r->getParam("h")->value().toInt() : 24;
    h = constrain(h, 1u, 24u * 7);
    size_t start = 0, n = 0;
    if (wtRows && historyTimeValid()) n = wtRange((uint32_t) time(nullptr) - h * 3600, start);
    WtHdr hdr = wtHdr;
    hdr.head = 0;
    hdr.count = n;
    size_t total = sizeof(WtHdr) + n * sizeof(WtRow);
    AsyncWebServerResponse *res = r->beginResponse("application/octet-stream", total,
        [hdr, start, n](uint8_t *buf, size_t maxLen, size_t index) -> size_t {
          size_t total = sizeof(WtHdr) + n * sizeof(WtRow);
          if (index >= total) return 0;
          size_t k = 0, len = min(maxLen, total - index);
          for (; k < len; k++) {
            size_t pos = index + k;
            if (pos < sizeof(WtHdr)) { buf[k] = ((const uint8_t *) &hdr)[pos]; continue; }
            pos -= sizeof(WtHdr);
            size_t row = (start + pos / sizeof(WtRow)) % WT_N;
            buf[k] = ((const uint8_t *) &wtRows[row])[pos % sizeof(WtRow)];
          }
          return len;
        });
    res->addHeader("Cache-Control", "no-store");
    r->send(res);
  });
  onPostJson("/api/v1/watchtrend", [](AsyncWebServerRequest *r, JsonDocument &d) {
    if (String(d["action"] | "") != "clear") { sendErr(r, 400, "Onbekende actie"); return; }
    wtRequestClear();
    sendOk(r);
  });
  // bediening: bedrijfsstanden, setpoints, weekprogramma's, "nu opwarmen"
  server.on("/api/v1/ctl", HTTP_GET, [](AsyncWebServerRequest *r) { if (!authOk(r)) return; String s; ctlJson(s, true); sendJson(r, 200, s); });
  onPostJson("/api/v1/ctl", [](AsyncWebServerRequest *r, JsonDocument &d) {
    String err, act = d["action"] | "";
    if (act == "prog_write") {            // {"action":"prog_write","blk":"cv"|"sww","days":[42 bytes, maandag eerst] of "text":"ma-vr 06:00-22:00"}
      int blk = String(d["blk"] | "") == "sww" ? 1 : String(d["blk"] | "") == "cv" ? 0 : -1;
      uint8_t days[42];
      if (blk < 0) { sendErr(r, 400, "blk: cv of sww"); return; }
      if (d["text"].is<const char *>()) { if (!ctlProgParse(blk, d["text"].as<String>(), days, err)) { sendErr(r, 400, err); return; } }
      else {
        JsonArray a = d["days"].as<JsonArray>();
        if (a.size() != 42) { sendErr(r, 400, "days: 42 getallen (7 dagen × 3 blokken × begin/eind, maandag eerst)"); return; }
        int i = 0; for (JsonVariant v : a) { int x = v | -1; if (x < 0 || x > 255) { sendErr(r, 400, "days: ongeldige waarde"); return; } days[i++] = x; }
      }
      if (!ctlProgSet(blk, days, d["keep"] | false, err)) { sendErr(r, 409, err); return; }
      sendOk(r); return;
    }
    if (act == "pause") {                 // {"action":"pause","value":seconden} – 0 = stoppen (RAM F1E8, geen EEPROM)
      float s = d["value"] | NAN;
      if (isnan(s) || s < 0 || s > 14400) { sendErr(r, 400, "value: 0–14400 seconden"); return; }
      if (!pzStart((uint32_t) s, s > 0 ? "handmatig" : "handmatig gestopt", true, err)) { sendErr(r, 409, err); return; }
      sendOk(r); return;
    }
    if (act == "pause_learn_reset") { pzLearnReset(); sendOk(r); return; }
    if (act == "prog_lead") { if (!ctlProgLead(d["lead"] | -1, err)) { sendErr(r, 400, err); return; } sendOk(r); return; }
    if (!ctlCmd(act, d["key"] | "", d["value"] | NAN, err)) { sendErr(r, 409, err); return; }
    sendOk(r);
  });
  server.on("/api/v1/writes", HTTP_GET, [](AsyncWebServerRequest *r) { if (!authOk(r)) return; String s; wrStatusJson(s); sendJson(r, 200, s); });

  server.on("/api/v1/config", HTTP_GET, [](AsyncWebServerRequest *r) {
    if (!authOk(r)) return;
    String s;
    configToJson(s, false);
    sendJson(r, 200, s);
  });
  onPostJson("/api/v1/config", [](AsyncWebServerRequest *r, JsonDocument &d) {
    String body, err;
    serializeJson(d, body);
    String oldSsid = cfg.wifiSsid, oldPass = cfg.wifiPass, oldHost = cfg.hostname, oldTz = cfg.tz;
    String oldMqtt = cfg.mqttHost + cfg.mqttPort + cfg.mqttUser + cfg.mqttPass + cfg.mqttPrefix + cfg.elecTopic + cfg.energyTopic + (cfg.copEnabled ? "C" : "c") + (cfg.mqttEnabled ? "1" : "0");
    String oldDisc = String(cfg.discovery) + cfg.discoveryPrefix;
    uint8_t oldAddr = cfg.loriaAddr;
    bool oldExt = cfg.extControl;
    if (!configFromJson(body, err)) { sendErr(r, 400, err); return; }
    String newMqtt = cfg.mqttHost + cfg.mqttPort + cfg.mqttUser + cfg.mqttPass + cfg.mqttPrefix + cfg.elecTopic + cfg.energyTopic + (cfg.copEnabled ? "C" : "c") + (cfg.mqttEnabled ? "1" : "0");
    bool reboot = oldSsid != cfg.wifiSsid || oldPass != cfg.wifiPass || oldHost != cfg.hostname || oldTz != cfg.tz || oldMqtt != newMqtt;
    if (!reboot && (oldDisc != String(cfg.discovery) + cfg.discoveryPrefix || oldExt != cfg.extControl)) mqttRequestDiscovery();
    if (oldExt != cfg.extControl) logf('I', "config", "Bediening via MQTT %s", cfg.extControl ? "aangezet" : "uitgezet");
    if (oldAddr != cfg.loriaAddr) logf('I', "config", "Loria-adres nu %u", cfg.loriaAddr);
    logf('I', "config", "Instellingen opgeslagen%s", reboot ? ", Loribus herstart" : "");
    sendJson(r, 200, reboot ? "{\"ok\":true,\"reboot\":true}" : "{\"ok\":true}");
    if (reboot) requestReboot(1500);
  });

  onPostJson("/api/v1/write", [](AsyncWebServerRequest *r, JsonDocument &d) {
    setWriteEnabled(d["enabled"] | false);
    sendOk(r);
  });
  onPostJson("/api/v1/leds", [](AsyncWebServerRequest *r, JsonDocument &d) {
    cfg.leds = d["on"] | true;
    configSave();
    sendOk(r);
  });

  onPostJson("/api/v1/read", [](AsyncWebServerRequest *r, JsonDocument &d) {
    String c = d["code"] | "";
    c.replace(" ", "");
    c.toUpperCase();
    if (c.startsWith("41") && c.length() == 8) c = c.substring(2);
    if (c.length() != 6) { sendErr(r, 400, "Geef 3 bytes, bijv. C4178F of 41 C4 17 8F"); return; }
    for (char ch : c) if (!isxdigit((unsigned char) ch)) { sendErr(r, 400, "Alleen hexadecimale tekens"); return; }
    if (readPending) { sendErr(r, 429, "Vorige vraag loopt nog"); return; }
    readPending = true;
    loriaReadOnce(strtoul(c.c_str(), nullptr, 16), readResult);
    sendOk(r, "Gevraagd");
  });
  server.on("/api/v1/read", HTTP_GET, [](AsyncWebServerRequest *r) { if (authOk(r)) sendJson(r, 200, lastRead); });

  // afwijkingsdetectie: opnieuw leren (1.18.19); aan/uit via /api/v1/config (anom_on)
  onPostJson("/api/v1/anomaly", [](AsyncWebServerRequest *r, JsonDocument &d) {
    String a = d["action"] | "";
    if (a != "relearn") { sendErr(r, 400, "Onbekende actie"); return; }
    anomRelearn();
    sendOk(r);
  });

  // expert: één waarde schrijven naar 87 8131–8300 (achter een code; ook "Schrijven toestaan" moet aan staan)
  onPostJson("/api/v1/expert", [](AsyncWebServerRequest *r, JsonDocument &d) {
    String err;
    if (!expertCmd(d["action"] | "", d["pin"] | "", d["addr"] | "", d["value"].is<int>() ? String((int) d["value"]) : String(d["value"] | ""), d["force"] | false, err)) {
      sendErr(r, err == "Onjuiste code." ? 403 : 409, err);
      return;
    }
    sendOk(r);
  });
  server.on("/api/v1/expert", HTTP_GET, [](AsyncWebServerRequest *r) { if (!authOk(r)) return; String s; expertStatusJson(s); sendJson(r, 200, s); });
  // apart pad (geen /api/v1/expert/...): de webserver zou dat anders naar de route hierboven sturen
  server.on("/api/v1/expertlog.csv", HTTP_GET, [](AsyncWebServerRequest *r) {
    if (!authOk(r)) return;
    if (!LittleFS.exists("/expert_writes.csv")) { sendErr(r, 404, "Nog geen schrijfacties"); return; }
    r->send(r->beginResponse(LittleFS, "/expert_writes.csv", "text/csv; charset=utf-8", true));
  });

  server.on("/api/v1/log", HTTP_GET, [](AsyncWebServerRequest *r) { if (authOk(r)) r->send(200, "text/plain; charset=utf-8", logDump()); });

  server.on("/api/v1/wifiscan", HTTP_GET, [](AsyncWebServerRequest *r) {
    if (!authOk(r)) return;
    int n = WiFi.scanComplete();
    if (n == WIFI_SCAN_FAILED) { WiFi.scanNetworks(true); sendJson(r, 202, "{\"busy\":true}"); return; }
    if (n == WIFI_SCAN_RUNNING) { sendJson(r, 202, "{\"busy\":true}"); return; }
    JsonDocument d;
    JsonArray a = d["nets"].to<JsonArray>();
    for (int i = 0; i < n; i++) {
      JsonObject o = a.add<JsonObject>();
      o["ssid"] = WiFi.SSID(i);
      o["rssi"] = WiFi.RSSI(i);
      o["open"] = WiFi.encryptionType(i) == WIFI_AUTH_OPEN;
    }
    WiFi.scanDelete();
    String s;
    serializeJson(d, s);
    sendJson(r, 200, s);
  });

  onPostJson("/api/v1/restart", [](AsyncWebServerRequest *r, JsonDocument &) {
    sendOk(r, "Herstart");
    requestReboot(800);
  });

  // firmware bijwerken: firmware.bin uploaden
  // Een eerder afgebroken upload (verbinding weg, pagina dicht) laat de updater "bezig" achter;
  // die wordt bij een nieuwe upload eerst opgeruimd. Elke fout komt in de foutmelding terug.
  server.on(
      "/api/v1/update", HTTP_POST,
      [](AsyncWebServerRequest *r) {
        if (!authOk(r)) return;
        if (updOk) { sendOk(r, "Firmware bijgewerkt, Loribus herstart"); requestReboot(1500); }
        else sendErr(r, 500, String("Bijwerken mislukt: ") + (updErr.length() ? updErr : String("onbekende fout")));
      },
      [](AsyncWebServerRequest *r, const String &fn, size_t index, uint8_t *data, size_t len, bool final) {
        if (!cfg.webPass.isEmpty() && !r->authenticate(cfg.webUser.length() ? cfg.webUser.c_str() : "admin", cfg.webPass.c_str())) return;
        if (index == 0) {
          updOk = false;
          updErr = "";
          logf('I', "update", "Firmware ontvangen: %s", fn.c_str());
          if (Update.isRunning()) {
            logf('W', "update", "Vorige, afgebroken upload opgeruimd");
            Update.abort();
          }
          if (len && data[0] != 0xE9) {
            updErr = "dit is geen firmwarebestand (gebruik loribus_x.y.z_update.bin)";
          } else {
            // geen historyFlush() hier: dat duurt seconden en blokkeert de webserver-taak (watchdog).
            // Bij de herstart na de update wordt de historie toch weggeschreven.
            if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH))
              updErr = String("start mislukt: ") + (Update.hasError() ? Update.errorString() : "geen geheugen of al bezig");
          }
          if (updErr.length()) logf('E', "update", "%s", updErr.c_str());
          else { otaActive = true; otaLastData = millis(); logf('I', "update", "Uitlezen Loria en MQTT gepauzeerd tijdens de upload"); }
        }
        otaLastData = millis();
        if (len && (index + len) / 262144 != index / 262144) logf('I', "update", "%u kB ontvangen", (unsigned) ((index + len) / 1024));
        if (updErr.length() || !Update.isRunning()) return;
        if (len && Update.write(data, len) != len) {
          updErr = String("schrijven mislukt: ") + Update.errorString();
          logf('E', "update", "%s", updErr.c_str());
          Update.abort();
          otaActive = false;
          return;
        }
        if (final) {
          otaActive = false;
          if (Update.end(true)) {
            updOk = true;
            logf('I', "update", "Firmware klaar (%u bytes)", (unsigned) (index + len));
          } else {
            updErr = String("afronden mislukt: ") + Update.errorString();
            logf('E', "update", "%s", updErr.c_str());
          }
        }
      });

  // noodnetwerk: alle onbekende adressen naar de webpagina (captive portal)
  server.onNotFound([](AsyncWebServerRequest *r) {
    if (apActive() && !r->url().startsWith("/api/")) { r->redirect("http://" + WiFi.softAPIP().toString() + "/"); return; }
    sendErr(r, 404, "Niet gevonden");
  });

  DefaultHeaders::Instance().addHeader("X-Loribus", LORIBUS_VERSION);
  server.begin();
  logf('I', "web", "Webserver gestart op poort 80");
}

void webLoop() {
  // upload afgebroken (verbinding weg): na 30 s zonder data de updater opruimen en alles hervatten
  // Let op: otaLastData wordt vanuit de webserver-taak (andere kern) gezet en kan dus nét nieuwer zijn dan
  // millis() hier; daarom met teken rekenen, anders lijkt een negatief verschil een enorme wachttijd.
  if (otaActive && (int32_t) (millis() - otaLastData) > 30000) {
    otaActive = false;
    updErr = "upload onderbroken (30 s geen data)";
    if (Update.isRunning()) Update.abort();
    logf('W', "update", "Upload afgebroken (30 s geen data); uitlezen hervat");
  }
  static uint32_t last = 0;
  if (millis() - last > 2000) { last = millis(); ws.cleanupClients(4); }
}
