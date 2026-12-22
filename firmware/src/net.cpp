// WiFi (met noodnetwerk), mDNS, tijd en MQTT
// MQTT draait in een eigen taak: een broker die niet reageert houdt de rest van Loribus niet op.
#include "loribus.h"
#include <WiFi.h>
#include <ESPmDNS.h>
#include <DNSServer.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <esp_ota_ops.h>
#include <mutex>
#include <deque>

static DNSServer dns;
static WiFiClient netClient;
static PubSubClient mqtt(netClient);
static bool ap = false;
static uint32_t staLostAt = 0, lastStaTry = 0;
static bool mdnsStarted = false, timeLogged = false;
static volatile bool mqttConnected = false;
static std::atomic<bool> wantPublish{false}, wantDiscovery{false};
InputAt inputAt;
struct OutMsg { String topic, payload; bool retain; };
static std::deque<OutMsg> outbox;
static std::mutex outMutex;

bool wifiOk() { return WiFi.status() == WL_CONNECTED; }
bool apActive() { return ap; }
bool mqttOk() { return mqttConnected; }
void mqttRequestPublish() { wantPublish = true; }
void mqttRequestDiscovery() { wantDiscovery = true; }

static String topic(const char *sub) { return cfg.mqttPrefix + "/" + sub; }

static void enqueue(const String &t, const String &p, bool retain) {
  if (!cfg.mqttEnabled) return;
  std::lock_guard<std::mutex> lk(outMutex);
  if (outbox.size() < 40) outbox.push_back({t, p, retain});
}

void mqttPublishDay(const String &json) { enqueue(topic("dag"), json, true); }

void mqttPublishAlert(AlertId id, bool on, const char *text) {
  enqueue(topic((String("melding/") + ALERTS[id].key).c_str()), on ? "ON" : "OFF", true);
  if (on) {
    JsonDocument d;
    d["id"] = ALERTS[id].key;
    d["naam"] = ALERTS[id].naam;
    d["tekst"] = text;
    d["tijd"] = (uint32_t) time(nullptr);
    String s;
    serializeJson(d, s);
    enqueue(topic("melding"), s, false);
  }
}

// ------------------------------------------------------------------ WiFi
static void startAp() {
  if (ap) return;
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP("Loribus-instellen", cfg.apPass.c_str());
  dns.start(53, "*", WiFi.softAPIP());
  ap = true;
  logf('W', "wifi", "Noodnetwerk 'Loribus-instellen' actief, ga naar http://%s", WiFi.softAPIP().toString().c_str());
}

static void stopAp() {
  if (!ap) return;
  dns.stop();
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  ap = false;
  logf('I', "wifi", "Noodnetwerk uit");
}

static void onWifi(WiFiEvent_t e, WiFiEventInfo_t info) {
  if (e == ARDUINO_EVENT_WIFI_STA_GOT_IP) {
    logf('I', "wifi", "Verbonden met '%s', IP %s, signaal %d dBm", WiFi.SSID().c_str(), WiFi.localIP().toString().c_str(), WiFi.RSSI());
    staLostAt = 0;
  } else if (e == ARDUINO_EVENT_WIFI_STA_DISCONNECTED) {
    if (!staLostAt) {
      staLostAt = millis() ? millis() : 1;
      logf('W', "wifi", "WiFi verbroken (reden %u)", info.wifi_sta_disconnected.reason);
    }
  }
}

// ------------------------------------------------------------------ MQTT (alleen in de MQTT-taak)
// Getal uit een MQTT-bericht: "1234", "1234 W", "1,234" of JSON zoals {"power":1234} / {"value":1.2}
static float payloadNumber(const String &msg, std::initializer_list<const char *> keys) {
  if (msg.startsWith("{")) {
    JsonDocument d;
    if (deserializeJson(d, msg)) return NAN;
    for (const char *k : keys)
      if (d[k].is<float>() || d[k].is<int>()) return d[k].as<float>();
      else if (d[k].is<const char *>()) return String(d[k].as<const char *>()).toFloat();
    for (JsonPair kv : d.as<JsonObject>())            // anders: het eerste getal in het bericht
      if (kv.value().is<float>() || kv.value().is<int>()) return kv.value().as<float>();
    return NAN;
  }
  String m = msg;
  m.replace(',', '.');
  const char *c = m.c_str();
  char *end;
  float v = strtof(c, &end);
  return end == c ? NAN : v;
}

static void onMqtt(char *t, uint8_t *payload, unsigned int len) {
  String tp(t);
  String msg;
  msg.reserve(len);
  for (unsigned i = 0; i < len; i++) msg += (char) payload[i];
  msg.trim();
  auto isOn = [&]() { return msg.equalsIgnoreCase("ON") || msg == "1" || msg.equalsIgnoreCase("true"); };
  if (cfg.copEnabled && tp == cfg.elecTopic) {
    float w = payloadNumber(msg, {"power", "vermogen", "value", "W", "measure_power"});
    if (!isnan(w)) { derivedSetElectric(cfg.elecKw ? w * 1000.0f : w); inputAt.elec = millis() | 1; }
    return;
  }
  if (tp == topic("invoer/net_vermogen")) { float v = payloadNumber(msg, {"power", "vermogen", "value", "W", "measure_power", "net"}); bsSetNetPower(v); if (!isnan(v)) inputAt.net = millis() | 1; return; }
  if (tp == topic("invoer/prijzen")) { bsSetPrices(msg); inputAt.prices = millis() | 1; return; }
  if (tp == topic("invoer/kamertemp_min")) { float v = payloadNumber(msg, {"value", "temperature"}); if (!isnan(v)) { bsSetRoomMin(v); inputAt.roomMin = millis() | 1; } return; }
  if (tp == topic("invoer/kamertemp_max")) { float v = payloadNumber(msg, {"value", "temperature"}); if (!isnan(v)) { bsSetRoomMax(v); inputAt.roomMax = millis() | 1; } return; }
  if (cfg.copEnabled && cfg.energyTopic.length() && tp == cfg.energyTopic) {
    float e = payloadNumber(msg, {"energy", "energie", "value", "kWh", "meter_power", "total"});
    if (!isnan(e)) { derivedSetEnergy(e); inputAt.energy = millis() | 1; }
    return;
  }
  String err;
  if (tp == topic("set/schrijven")) { setWriteEnabled(isOn()); wantPublish = true; }
  else if (tp == topic("set/leds")) {
    cfg.leds = isOn();
    configSave();
    wantPublish = true;
  } else if (tp == topic("set/herstart")) requestReboot();
  else if (tp == topic("set/zonnestroom") || tp == topic("set/dynamisch_tarief") || tp == topic("set/blokstook")) {
    // vervallen in 1.13: te veel EEPROM-schrijfacties
    logf('W', "mqtt", "%s genegeerd: dagelijkse blokstook, zonneboost en dynamisch tarief zijn vervallen (EEPROM-levensduur); gebruik de pauzes (Slim stoken, set/pauze)", tp.c_str());
  }
  else if (tp == topic("set/seizoen")) logf('W', "mqtt", "set/seizoen genegeerd: seizoensprofielen zijn vervallen (1.15.2); gebruik de Bediening");
  // bediening (bedrijfsstanden, temperaturen, nu opwarmen): alleen als "Bediening via MQTT" aan staat
  else if (tp == topic("set/kamersetpoint") || tp == topic("set/kamer_comfort") || tp == topic("set/modus_cv") || tp == topic("set/modus_tapwater") || tp == topic("set/kamer_eco") ||
           tp == topic("set/sww_comfort") || tp == topic("set/sww_eco") || tp == topic("set/nu_opwarmen") ||
           tp == topic("set/stooklijn_helling") || tp == topic("set/stooklijn_verschuiving") || tp == topic("set/max_aanvoer") || tp == topic("set/par7") || tp == topic("set/par8") || tp == topic("set/par71") ||
           tp == topic("set/par73")) {
    String key = tp.substring(topic("set/").length());
    if (key == "kamersetpoint" || key == "kamer_comfort") key = "kamer";   // comfort (87 8247); kamersetpoint = oude naam
    if (!cfg.extControl) { logf('W', "mqtt", "%s geweigerd: 'Bediening via MQTT' staat uit (Instellingen → MQTT)", key.c_str()); return; }
    bool ok;
    if (key == "nu_opwarmen") ok = ctlCmd(isOn() ? "heat_now" : "heat_stop", "", NAN, err);
    else if (key.startsWith("modus_")) {
      int m = ctlModeFromText(msg);
      if (m < 0) { logf('W', "mqtt", "%s: onbekende stand '%s' (uit, eco, comfort, prog)", key.c_str(), msg.c_str()); return; }
      ok = ctlCmd("write", key, m, err);
    } else if (key.startsWith("par")) {   // installateursinstellingen: 1/0, ON/OFF, true/false of {"value": 1}
      float x = payloadNumber(msg, {"value"});
      if (isnan(x)) x = isOn() ? 1 : (msg.equalsIgnoreCase("OFF") || msg.equalsIgnoreCase("false")) ? 0 : NAN;
      ok = ctlCmd("write", key, x, err);
    } else ok = ctlCmd("write", key, payloadNumber(msg, {"value", "temperature"}), err);
    if (!ok) {
      logf('W', "mqtt", "%s geweigerd: %s", key.c_str(), err.c_str());
      JsonDocument d; d["key"] = key; d["result"] = "GEWEIGERD"; d["msg"] = err; d["t"] = (uint32_t) time(nullptr);
      String s; serializeJson(d, s);
      mqtt.publish(topic("bediening/resultaat").c_str(), s.c_str(), false);
    }
  }
  // weekprogramma's: tekst zoals "ma-vr 06:00-22:00; za,zo 08:00-23:00" (werkgeheugen, geen EEPROM-slijtage)
  else if (tp == topic("set/programma/verwarming") || tp == topic("set/programma/tapwater") || tp == topic("set/programma/leidend")) {
    if (!cfg.extControl) { logf('W', "mqtt", "%s geweigerd: 'Bediening via MQTT' staat uit", tp.c_str()); return; }
    bool ok;
    if (tp.endsWith("leidend")) { String m = msg; m.toLowerCase(); m.trim(); ok = ctlProgLead(m == "loribus" || m == "1" ? 1 : m == "display" || m == "0" ? 0 : -1, err); }
    else {
      int blk = tp.endsWith("tapwater") ? 1 : 0;
      uint8_t days[42];
      ok = ctlProgParse(blk, msg, days, err) && ctlProgSet(blk, days, false, err);
    }
    if (!ok) {
      logf('W', "mqtt", "%s geweigerd: %s", tp.c_str(), err.c_str());
      JsonDocument d; d["key"] = tp.substring(topic("set/").length()); d["result"] = "GEWEIGERD"; d["msg"] = err; d["t"] = (uint32_t) time(nullptr);
      String s; serializeJson(d, s);
      mqtt.publish(topic("bediening/resultaat").c_str(), s.c_str(), false);
    }
    wantPublish = true;
  }
  // pauze in de verwarming (RAM F1E8): seconden, 0 = stoppen; JSON {"seconden":..} of {"minuten":..} mag ook
  else if (tp == topic("set/pauze")) {
    if (!cfg.extControl) { logf('W', "mqtt", "set/pauze geweigerd: 'Bediening via MQTT' staat uit"); return; }
    float s = payloadNumber(msg, {"seconden", "seconds", "value"});
    if (isnan(s)) { float m = payloadNumber(msg, {"minuten", "minutes"}); if (!isnan(m)) s = m * 60; }
    String m = msg; m.trim(); m.toLowerCase();
    if (m == "uit" || m == "off" || m == "stop") s = 0;
    if (isnan(s) || s < 0 || s > 14400) { logf('W', "mqtt", "set/pauze: ongeldige waarde '%s' (seconden 0–14400)", msg.c_str()); return; }
    if (!pzStart((uint32_t) s, s > 0 ? "handmatig" : "handmatig gestopt", true, err)) {
      logf('W', "mqtt", "set/pauze geweigerd: %s", err.c_str());
      JsonDocument d; d["key"] = "pauze"; d["result"] = "GEWEIGERD"; d["msg"] = err; d["t"] = (uint32_t) time(nullptr);
      String sj; serializeJson(d, sj);
      mqtt.publish(topic("bediening/resultaat").c_str(), sj.c_str(), false);
    }
    wantPublish = true;
  }
}

static String devId() {
  uint8_t m[6];
  WiFi.macAddress(m);
  char b[20];
  snprintf(b, sizeof b, "loribus_%02x%02x%02x", m[3], m[4], m[5]);
  return b;
}

// Home Assistant-discovery; openHAB (MQTT-binding) en Domoticz (MQTT Auto Discovery) lezen hetzelfde formaat
static void publishDiscovery() {
  const String id = devId();
  const String avail = topic("status");
  auto dev = [&](JsonDocument &d) {
    JsonObject o = d["dev"].to<JsonObject>();
    o["ids"][0] = id;
    o["name"] = "Loribus";
    o["mf"] = "Loribus (zelfbouw)";
    o["mdl"] = "Loria Duo RS485-uitlezing";
    o["sw"] = LORIBUS_VERSION;
    o["cu"] = "http://" + WiFi.localIP().toString();
    d["avty_t"] = avail;
  };
  auto send = [&](const char *comp, const char *key, JsonDocument &d) {
    String t = cfg.discoveryPrefix + "/" + comp + "/" + id + "/" + key + "/config";
    String s;
    serializeJson(d, s);
    mqtt.publish(t.c_str(), s.c_str(), true);
  };
  struct S { const char *key, *name, *unit, *dc, *sc; const char *cat; };
  const S sensors[] = {
    {"aanvoer", "Aanvoertemperatuur", "°C", "temperature", "measurement", nullptr},
    {"retour", "Retourtemperatuur", "°C", "temperature", "measurement", nullptr},
    {"tapwater", "Tapwatertemperatuur", "°C", "temperature", "measurement", nullptr},
    {"buiten", "Buitentemperatuur", "°C", "temperature", "measurement", nullptr},
    {"gewenste_aanvoer", "Gewenste aanvoertemperatuur", "°C", "temperature", "measurement", nullptr},
    {"aanvoerdoel", "Actief aanvoerdoel", "°C", "temperature", "measurement", nullptr},
    {"gewenste_kamer", "Gewenste kamertemperatuur", "°C", "temperature", "measurement", nullptr},
    {"sww_setpoint", "Tapwater-setpoint", "°C", "temperature", "measurement", nullptr},
    {"buitenunit", "Buitenunit luchttemperatuur", "°C", "temperature", "measurement", "diagnostic"},
    {"debiet", "Debiet", "L/min", "volume_flow_rate", "measurement", nullptr},
    {"pompsnelheid", "Circulatiepomp snelheid", "%", nullptr, "measurement", nullptr},
    {"delta_t", "Delta T", "K", nullptr, "measurement", nullptr},
    {"thermisch_vermogen", "Thermisch vermogen", "kW", "power", "measurement", nullptr},
    {"cop_geschat", "COP (geschat)", nullptr, nullptr, "measurement", nullptr},
    {"warmte_cv_totaal", "Warmte CV totaal", "kWh", "energy", "total_increasing", nullptr},
    {"warmte_sww_totaal", "Warmte tapwater totaal", "kWh", "energy", "total_increasing", nullptr},
    {"compressorstarts_vandaag", "Compressorstarts vandaag", nullptr, nullptr, "total_increasing", nullptr},
    {"ontdooien_vandaag", "Ontdooicycli vandaag", nullptr, nullptr, "total_increasing", nullptr},
    {"bedrijfsfase", "Bedrijfsfase", nullptr, nullptr, nullptr, nullptr},
    {"buiten_gem", "Buitentemperatuur gemiddeld", "°C", "temperature", "measurement", nullptr},
    {"warmte_cv_kw", "Warmteafgifte CV (Loria)", "kW", "power", "measurement", nullptr},
    {"warmte_sww_kw", "Warmteafgifte tapwater (Loria)", "kW", "power", "measurement", nullptr},
    {"koudemiddel", "Koudemiddel plaatwisselaar", "°C", "temperature", "measurement", "diagnostic"},
    {"bijverwarming_vandaag", "Bijverwarming vandaag", "kWh", "energy", "total_increasing", nullptr},
    {"compressorstarts", "Compressorstarts totaal", nullptr, nullptr, "total_increasing", "diagnostic"},
    {"loria_firmware", "Firmware Loria", nullptr, nullptr, nullptr, "diagnostic"},
    {"pauze/rest_s", "Pauze verwarming resterend", "s", "duration", "measurement", nullptr},
    {"pauze/reden", "Pauze verwarming reden", nullptr, nullptr, nullptr, nullptr},
    {"pauze/laatste", "Pauze laatste beslissing", nullptr, nullptr, nullptr, "diagnostic"},
    {"storing_code", "Storingscode Loria", nullptr, nullptr, nullptr, nullptr},
    {"storing_tekst", "Storing Loria", nullptr, nullptr, nullptr, nullptr},
    {"scop_seizoen", "SCOP seizoen", nullptr, nullptr, "measurement", nullptr},
    {"scop_30d", "SCOP 30 dagen", nullptr, nullptr, "measurement", nullptr},
    {"scop_7d", "SCOP 7 dagen", nullptr, nullptr, "measurement", nullptr},
    {"scop_gemeten_dagen", "SCOP gemeten dagen", nullptr, nullptr, nullptr, "diagnostic"},
  };
  for (const S &s : sensors) {
    JsonDocument d;
    String obj(s.key);
    obj.replace("/", "_");               // object-id zonder '/' (blokstook/status → blokstook_status)
    d["name"] = s.name;
    d["uniq_id"] = id + "_" + obj;
    d["stat_t"] = topic(s.key);
    if (s.unit) d["unit_of_meas"] = s.unit;
    if (s.dc) d["dev_cla"] = s.dc;
    if (s.sc) d["stat_cla"] = s.sc;
    if (s.cat) d["ent_cat"] = s.cat;
    dev(d);
    send("sensor", obj.c_str(), d);
  }
  // COP en elektrisch alleen als dat aan staat; anders weghalen (leeg bericht = entiteit verwijderen)
  const S elSensors[] = {
    {"cop", "COP", nullptr, nullptr, "measurement", nullptr},
    {"elektrisch_vermogen", "Elektrisch vermogen", "W", "power", "measurement", nullptr},
    {"elektrisch_totaal", "Elektrisch totaal", "kWh", "energy", "total_increasing", nullptr},
  };
  for (const S &s : elSensors) {
    if (!cfg.copEnabled) {
      String t = cfg.discoveryPrefix + "/sensor/" + id + "/" + s.key + "/config";
      mqtt.publish(t.c_str(), "", true);
      continue;
    }
    JsonDocument d;
    d["name"] = s.name;
    d["uniq_id"] = id + "_" + s.key;
    d["stat_t"] = topic(s.key);
    if (s.unit) d["unit_of_meas"] = s.unit;
    if (s.dc) d["dev_cla"] = s.dc;
    if (s.sc) d["stat_cla"] = s.sc;
    dev(d);
    send("sensor", s.key, d);
  }
  struct B { const char *key, *name, *dc; const char *cat; };
  const B bins[] = {{"compressor", "Compressor", "running", nullptr}, {"tapwater_actief", "Tapwater wordt verwarmd", "heat", nullptr},
                    {"ontdooien", "Ontdooien", "cold", nullptr}, {"loria_verbonden", "Loria-verbinding", "connectivity", "diagnostic"},
                    {"bijverwarming_aan", "Elektrische bijverwarming", "heat", nullptr}, {"boost_actief", "Boost tapwater", "heat", nullptr},
                    {"element_tapwater_aan", "Element tapwater", "heat", nullptr},
                    {"noodbedrijf_actief", "Noodbedrijf", "problem", nullptr}};
  for (const B &b : bins) {
    JsonDocument d;
    d["name"] = b.name;
    d["uniq_id"] = id + "_" + b.key;
    d["stat_t"] = topic(b.key);
    d["dev_cla"] = b.dc;
    if (b.cat) d["ent_cat"] = b.cat;
    dev(d);
    send("binary_sensor", b.key, d);
  }
  for (int i = 0; i < AL_N; i++) {
    JsonDocument d;
    d["name"] = String("Melding ") + ALERTS[i].naam;
    d["uniq_id"] = id + "_melding_" + ALERTS[i].key;
    d["stat_t"] = topic((String("melding/") + ALERTS[i].key).c_str());
    d["dev_cla"] = "problem";
    dev(d);
    send("binary_sensor", (String("melding_") + ALERTS[i].key).c_str(), d);
  }
  const char *sw[][3] = {{"leds", "Status-LED's", "set/leds"}, {"schrijven", "Schrijven naar Loria toestaan", "set/schrijven"}};
  // vervallen in 1.13: afmelden
  for (const char *k : {"blokstook_aan", "zonnestroom", "dynamisch_tarief"}) {
    String t = cfg.discoveryPrefix + "/switch/" + id + "/" + k + "/config";
    mqtt.publish(t.c_str(), "", true);
  }
  // vervallen in 1.15.2: seizoensprofielen; bewaarde (retained) waarden wissen
  for (const char *k : {"seizoen/profiel", "seizoen/modus", "seizoen/buiten_7d"}) mqtt.publish(topic(k).c_str(), "", true);
  // vervallen in 1.15.1 (blokstook-code verwijderd): afmelden
  for (const char *k : {"blokstook_status", "blokstook_emmer", "blokstook_setpoint", "slim_reden"})
    mqtt.publish((cfg.discoveryPrefix + "/sensor/" + id + "/" + k + "/config").c_str(), "", true);
  mqtt.publish((cfg.discoveryPrefix + "/binary_sensor/" + id + "/melding_blokstook/config").c_str(), "", true);
  for (auto &s : sw) {
    JsonDocument d;
    d["name"] = s[1];
    d["uniq_id"] = id + "_" + s[0];
    d["stat_t"] = topic(s[0]);
    d["cmd_t"] = topic(s[2]);
    d["ent_cat"] = "config";
    dev(d);
    send("switch", s[0], d);
  }
  // tot 1.15: los "Kamersetpoint instellen" (toonde het actieve setpoint); nu "Kamersetpoint comfort" bij de bediening
  mqtt.publish((cfg.discoveryPrefix + "/number/" + id + "/kamersetpoint/config").c_str(), "", true);
  // bediening: alleen aanmelden als "Bediening via MQTT" aan staat; anders weghalen (lege config)
  {
    auto drop = [&](const char *comp, const char *key) {
      String t = cfg.discoveryPrefix + "/" + comp + "/" + id + "/" + key + "/config";
      mqtt.publish(t.c_str(), "", true);
    };
    const char *modes[][2] = {{"modus_cv", "Bedrijfsstand verwarming"}, {"modus_tapwater", "Bedrijfsstand tapwater"}};
    for (auto &m : modes) {
      if (!cfg.extControl) { drop("select", m[0]); continue; }
      JsonDocument d;
      d["name"] = m[1];
      d["uniq_id"] = id + "_" + m[0];
      d["stat_t"] = topic((String(m[0]) + "_tekst").c_str());
      d["cmd_t"] = topic((String("set/") + m[0]).c_str());
      JsonArray o = d["options"].to<JsonArray>();
      for (const char *x : {"Uit", "Eco", "Comfort", "PROG"}) o.add(x);
      dev(d);
      send("select", m[0], d);
    }
    struct N { const char *key, *name, *state; float lo, hi, step; };
    const N nums[] = {{"kamer_comfort", "Kamersetpoint comfort", "kamer_comfort", 16, 24, 0.5f},
                      {"kamer_eco", "Kamersetpoint eco", "kamer_eco", 16, 24, 0.5f},
                      {"sww_comfort", "Tapwater comfort", "sww_comfort", 45, 60, 1},
                      {"sww_eco", "Tapwater eco", "sww_eco", 35, 50, 1}};
    for (auto &n : nums) {
      if (!cfg.extControl) { drop("number", n.key); continue; }
      JsonDocument d;
      d["name"] = n.name;
      d["uniq_id"] = id + "_set_" + n.key;
      d["stat_t"] = topic(n.state);
      d["cmd_t"] = topic((String("set/") + n.key).c_str());
      d["min"] = n.lo; d["max"] = n.hi; d["step"] = n.step;
      d["unit_of_meas"] = "°C";
      d["mode"] = "box";
      dev(d);
      send("number", (String("set_") + n.key).c_str(), d);
    }
    // installateursinstellingen (1.18): stooklijnhelling en vijf parameters; schrijven naar het EEPROM, telt mee in de schrijfbewaking
    struct IN { const char *key, *name, *unit; float lo, hi, step; };
    const IN inums[] = {{"stooklijn_helling", "Stooklijn helling (par. 30)", nullptr, 0.2f, 1.5f, 0.1f},
                        {"stooklijn_verschuiving", "Stooklijn verschuiving (par. 31)", "K", -5, 5, 0.1f},
                        {"max_aanvoer", "Max. aanvoertemperatuur (par. 32)", "°C", 30, 45, 1}};
    for (auto &n : inums) {
      String obj = String("set_") + n.key;
      if (!cfg.extControl) { drop("number", obj.c_str()); continue; }
      JsonDocument d;
      d["name"] = n.name;
      d["uniq_id"] = id + "_" + obj;
      d["stat_t"] = topic(n.key);
      d["cmd_t"] = topic((String("set/") + n.key).c_str());
      d["min"] = n.lo; d["max"] = n.hi; d["step"] = n.step;
      if (n.unit) d["unit_of_meas"] = n.unit;
      d["mode"] = "box";
      d["ent_cat"] = "config";
      dev(d);
      send("number", obj.c_str(), d);
    }
    const char *pars[][2] = {{"par7", "Verbod elektrisch element CV (par. 7)"}, {"par8", "Verbod elektrisch element tapwater (par. 8)"},
                             {"par71", "Automatische omschakeling stand-by (par. 71)"}, {"par73", "Antilegionella (par. 73)"}};
    for (auto &pr : pars) {
      String obj = String("set_") + pr[0];
      if (!cfg.extControl) { drop("switch", obj.c_str()); continue; }
      JsonDocument d;
      d["name"] = pr[1];
      d["uniq_id"] = id + "_" + obj;
      d["stat_t"] = topic(pr[0]);
      d["cmd_t"] = topic((String("set/") + pr[0]).c_str());
      d["pl_on"] = "1"; d["pl_off"] = "0";
      d["ent_cat"] = "config";
      dev(d);
      send("switch", obj.c_str(), d);
    }
    drop("switch", "set_par79");   // par. 79 weggehaald in 1.18.2: oude schakelaar uit Home Assistant verwijderen
    if (!cfg.extControl) drop("switch", "nu_opwarmen");
    else {
      JsonDocument d;
      d["name"] = "Tapwater nu opwarmen";
      d["uniq_id"] = id + "_nu_opwarmen";
      d["stat_t"] = topic("nu_opwarmen");
      d["cmd_t"] = topic("set/nu_opwarmen");
      dev(d);
      send("switch", "nu_opwarmen", d);
    }
  }
  {
    JsonDocument d;
    d["name"] = "Herstart";
    d["uniq_id"] = id + "_herstart";
    d["cmd_t"] = topic("set/herstart");
    d["pl_prs"] = "1";
    d["dev_cla"] = "restart";
    d["ent_cat"] = "diagnostic";
    dev(d);
    send("button", "herstart", d);
  }
  logf('I', "mqtt", "Discovery verstuurd naar %s/... (Home Assistant, openHAB, Domoticz)", cfg.discoveryPrefix.c_str());
}

static int pubFault = -1;                 // 1.18.15: laatst verstuurde storing en SCOP; bij elke nieuwe verbinding opnieuw
static uint32_t pubScopSeq = 0xFFFFFFFF;

static void publishState() {
  String s = stateJson();
  mqtt.publish(topic("state").c_str(), s.c_str());
  char buf[24];
  for (size_t i = 0; i < NREGS; i++) {
    float x = rv(REGS[i].key);
    if (isnan(x)) continue;
    snprintf(buf, sizeof buf, "%.*f", decDecimals(REGS[i].dec), x);
    mqtt.publish(topic(REGS[i].key).c_str(), buf, true);
  }
  auto pubF = [&](const char *k, float v, int dec) {
    if (isnan(v)) return;
    snprintf(buf, sizeof buf, "%.*f", dec, v);
    mqtt.publish(topic(k).c_str(), buf, true);
  };
  auto pubB = [&](const char *k, bool v) { mqtt.publish(topic(k).c_str(), v ? "ON" : "OFF", true); };
  pubF("delta_t", der.dT, 2);
  pubF("thermisch_vermogen", der.pTh, 3);
  pubF("thermisch_vermogen_debiet", der.pThFlow, 3);
  // geschatte COP: altijd (ook naast de gemeten COP); 0 als de compressor stilstaat, zodat de waarde niet blijft hangen
  pubF("cop_geschat", isnan(der.copEst) && !der.comp ? 0.0f : der.copEst, 2);
  pubF("warmte_cv_totaal", der.totCv, 1);
  pubF("warmte_sww_totaal", der.totSww, 1);
  if (cfg.copEnabled) {
    pubF("cop", der.cop, 2);
    pubF("elektrisch_vermogen", der.pEl, 0);
    pubF("elektrisch_totaal", der.totEl, 2);
  }
  pubF("compressorstarts_vandaag", der.startsToday, 0);
  pubF("ontdooien_vandaag", der.defrostsToday, 0);
  pubF("ontdooien_minuten_vandaag", der.defrostSecToday / 60, 0);
  pubF("compressor/draaiperiodes_vandaag", der.runsToday, 0);
  pubF("compressor/looptijd_vandaag_min", (der.runSecToday + der.curRunSec) / 60, 0);
  pubF("compressor/gem_periode_min", der.runsToday ? der.runSecToday / der.runsToday / 60.0f : NAN, 1);
  pubF("compressor/kortste_periode_min", der.runsToday ? der.runMinSec / 60.0f : NAN, 1);
  pubF("compressor/last_gem", der.loadAvgToday, 0);
  pubF("compressor/last", rv("compressor_last"), 0);
  {
    String c; ctlJson(c, false); JsonDocument cd; deserializeJson(cd, c);
    if (!cd["clock"]["diff_min"].isNull()) pubF("klok_afwijking_min", cd["clock"]["diff_min"].as<float>(), 0);
  }
  mqtt.publish(topic("bedrijfsfase").c_str(), der.fase, true);
  {
    float mc = rv("modus_cv"), mt = rv("modus_tapwater");
    if (!isnan(mc)) mqtt.publish(topic("modus_cv_tekst").c_str(), ctlModeName((int) mc), true);
    if (!isnan(mt)) mqtt.publish(topic("modus_tapwater_tekst").c_str(), ctlModeName((int) mt), true);
    mqtt.publish(topic("programma/verwarming").c_str(), ctlProgText(false).c_str(), true);
    mqtt.publish(topic("programma/tapwater").c_str(), ctlProgText(true).c_str(), true);
    { String r = ctlProgCompact(0); if (r.length()) mqtt.publish(topic("programma/verwarming_rooster").c_str(), r.c_str(), true); }
    { String r = ctlProgCompact(1); if (r.length()) mqtt.publish(topic("programma/tapwater_rooster").c_str(), r.c_str(), true); }
    static uint32_t seenSeq = 0;
    uint32_t sq = ctlJobSeq();
    if (sq != seenSeq) { seenSeq = sq; mqtt.publish(topic("bediening/resultaat").c_str(), ctlJobResultJson().c_str(), false); }
  }
  pubB("compressor", der.comp);
  pubB("pauze/actief", pzInfo.active);
  pubF("pauze/rest_s", pzInfo.remain, 0);
  mqtt.publish(topic("pauze/reden").c_str(), pzInfo.active ? (pzInfo.own ? pzInfo.why : "Loria (par. 36)") : "", true);
  mqtt.publish(topic("pauze/laatste").c_str(), pzInfo.last, true);
  pubF("pauze/vandaag_aantal", pzInfo.countToday, 0);
  pubF("pauze/vandaag_auto_min", pzInfo.secToday / 60, 0);
  {
    static uint32_t seenLearn = 0;
    if (pzLearnSeq() != seenLearn) {
      seenLearn = pzLearnSeq();
      JsonDocument ld; pzLearnJson(ld.to<JsonArray>());
      String ls; serializeJson(ld, ls);
      mqtt.publish(topic("pauze/geleerd").c_str(), ls.c_str(), true);
    }
  }
  if (bsPlanChanged.exchange(false)) { String pl; bsSlimJson(pl); mqtt.publish(topic("slim/plan").c_str(), pl.c_str(), true); }
  {
    // 1.18.15: storing (code komt als register storing_code al mee) en SCOP (1× per dag nieuw)
    if (faultActive() != pubFault) { pubFault = faultActive(); mqtt.publish(topic("storing_tekst").c_str(), faultText(pubFault).c_str(), true); }
    if (scopSeq() != pubScopSeq) {
      pubScopSeq = scopSeq();
      pubF("scop_seizoen", scopValue(0), 2);
      pubF("scop_30d", scopValue(30), 2);
      pubF("scop_7d", scopValue(7), 2);
      pubF("scop_gemeten_dagen", scopMeasDays(), 0);
      pubF("scop_dagen", scopDays(), 0);
    }
  }
  { JsonDocument ad; anomJson(ad.to<JsonObject>()); String as; serializeJson(ad, as); mqtt.publish(topic("afwijking").c_str(), as.c_str(), true); }
  pubB("bijverwarming_aan", der.heater);
  pubB("element_tapwater_aan", der.dhwEl);
  pubF("bijverwarming_vandaag", der.heaterKwhToday, 2);
  pubB("boost_actief", der.boost);
  pubB("noodbedrijf_actief", der.emergency);
  pubB("tapwater_actief", der.sww);
  { String c; ctlJson(c, false); JsonDocument cd; deserializeJson(cd, c); pubB("nu_opwarmen", cd["heat_now"]["active"] | false); }
  pubB("bediening_via_mqtt", cfg.extControl);
  pubB("ontdooien", der.defrost);
  pubB("loria_verbonden", loriaOnline);
  pubB("schrijven", writeEnabled);
  pubB("leds", cfg.leds);
}

static void mqttTask(void *) {
  uint32_t lastTry = 0;
  bool wasConnected = false;
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(20));
    if (!cfg.mqttEnabled || cfg.mqttHost.isEmpty() || !wifiOk()) {
      if (mqtt.connected()) mqtt.disconnect();
      mqttConnected = false;
      continue;
    }
    if (!mqtt.connected()) {
      mqttConnected = false;
      if (wasConnected) { logf('W', "mqtt", "Verbinding met broker verbroken"); wasConnected = false; }
      if (lastTry && millis() - lastTry < 10000) continue;
      lastTry = millis();
      mqtt.setServer(cfg.mqttHost.c_str(), cfg.mqttPort);
      mqtt.setCallback(onMqtt);
      mqtt.setBufferSize(16384);
      mqtt.setSocketTimeout(3);
      mqtt.setKeepAlive(30);
      String id = devId();
      String will = topic("status");
      bool ok = cfg.mqttUser.length()
                    ? mqtt.connect(id.c_str(), cfg.mqttUser.c_str(), cfg.mqttPass.c_str(), will.c_str(), 0, true, "offline")
                    : mqtt.connect(id.c_str(), will.c_str(), 0, true, "offline");
      if (!ok) { logf('W', "mqtt", "Verbinden met %s:%u mislukt (status %d)", cfg.mqttHost.c_str(), cfg.mqttPort, mqtt.state()); continue; }
      logf('I', "mqtt", "Verbonden met %s:%u", cfg.mqttHost.c_str(), cfg.mqttPort);
      mqtt.publish(will.c_str(), "online", true);
      mqtt.subscribe(topic("set/#").c_str());
      mqtt.subscribe(topic("invoer/net_vermogen").c_str());
      mqtt.subscribe(topic("invoer/prijzen").c_str());
      mqtt.subscribe(topic("invoer/kamertemp_min").c_str());
      mqtt.subscribe(topic("invoer/kamertemp_max").c_str());
      if (cfg.copEnabled && cfg.elecTopic.length()) mqtt.subscribe(cfg.elecTopic.c_str());
      if (cfg.copEnabled && cfg.energyTopic.length()) mqtt.subscribe(cfg.energyTopic.c_str());
      pubFault = -1; pubScopSeq = 0xFFFFFFFF;
      mqttConnected = wasConnected = true;
      if (cfg.discovery) wantDiscovery = true;
      for (int i = 0; i < AL_N; i++)
        mqtt.publish(topic((String("melding/") + ALERTS[i].key).c_str()).c_str(), alertActive[i] ? "ON" : "OFF", true);
      wantPublish = true;
    }
    mqtt.loop();
    if (wantDiscovery.exchange(false) && cfg.discovery) publishDiscovery();
    if (otaActive) continue;          // firmware-upload: MQTT even stil
    if (wantPublish.exchange(false)) publishState();
    for (int n = 0; n < 10; n++) {
      OutMsg m;
      {
        std::lock_guard<std::mutex> lk(outMutex);
        if (outbox.empty()) break;
        m = outbox.front();
        outbox.pop_front();
      }
      mqtt.publish(m.topic.c_str(), m.payload.c_str(), m.retain);
    }
  }
}

void netBegin() {
  WiFi.onEvent(onWifi);
  WiFi.persistent(false);
  WiFi.setHostname(cfg.hostname.c_str());
  WiFi.setAutoReconnect(true);
  if (cfg.wifiSsid.length()) {
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
    WiFi.begin(cfg.wifiSsid.c_str(), cfg.wifiPass.c_str());
    staLostAt = millis() ? millis() : 1;
    logf('I', "wifi", "Verbinden met '%s'...", cfg.wifiSsid.c_str());
  } else {
    startAp();
  }
  configTzTime(cfg.tz.c_str(), cfg.ntp.c_str(), "time.google.com");
  xTaskCreatePinnedToCore(mqttTask, "mqtt", 8192, nullptr, 1, nullptr, 0);
}

void netLoop() {
  if (ap) dns.processNextRequest();
  uint32_t now = millis();
  // geen WiFi na 60 s: noodnetwerk erbij; WiFi blijft het intussen proberen
  if (cfg.wifiSsid.length()) {
    if (!wifiOk() && staLostAt && now - staLostAt > 60000) startAp();
    if (wifiOk() && ap && WiFi.softAPgetStationNum() == 0) stopAp();
    if (!wifiOk() && now - lastStaTry > 30000) { lastStaTry = now; WiFi.reconnect(); }
  }
  if (wifiOk() && !mdnsStarted) {
    if (MDNS.begin(cfg.hostname.c_str())) {
      MDNS.addService("http", "tcp", 80);
      mdnsStarted = true;
      logf('I', "net", "Bereikbaar op http://%s.local", cfg.hostname.c_str());
    }
  }
  if (!timeLogged && historyTimeValid()) {
    timeLogged = true;
    time_t t = time(nullptr);
    struct tm tm;
    localtime_r(&t, &tm);
    char b[32];
    strftime(b, sizeof b, "%d-%m-%Y %H:%M", &tm);
    logf('I', "tijd", "Tijd gesynchroniseerd: %s", b);
  }
}

// ------------------------------------------------------------------ JSON met de complete toestand
static void putF(JsonObject o, const char *k, float v, int dec) {
  if (isnan(v)) o[k] = nullptr;
  else o[k] = serialized(String(v, dec));
}

String stateJson() {
  JsonDocument d;
  d["t"] = (uint32_t) time(nullptr);
  d["online"] = (bool) loriaOnline;
  d["fase"] = der.fase;
  d["comp"] = der.comp;
  d["sww"] = der.sww;
  d["defrost"] = der.defrost;
  d["write"] = (bool) writeEnabled;
  d["write_left"] = writeEnabled ? (int) ((15UL * 60 * 1000 - (millis() - writeEnabledAt)) / 1000) : 0;
  d["leds"] = cfg.leds;
  d["leds_now"] = ledsAllowed();
  JsonObject v = d["v"].to<JsonObject>();
  for (size_t i = 0; i < NREGS; i++) {
    float x = rv(REGS[i].key);
    putF(v, REGS[i].key, x, decDecimals(REGS[i].dec));
  }
  pzJson(d["pz"].to<JsonObject>());
  JsonObject de = d["d"].to<JsonObject>();
  putF(de, "delta_t", der.dT, 2);
  putF(de, "p_th", der.pTh, 3);
  putF(de, "p_el", der.pEl, 0);
  putF(de, "cop", der.cop, 2);
  putF(de, "cop_est", der.copEst, 2);
  putF(de, "p_th_flow", der.pThFlow, 3);
  de["p_th_src"] = der.pThSrc == 1 ? "loria" : der.pThSrc == 2 ? "debiet" : "";
  de["cop_est_factor"] = cfg.copEstFactor;
  de["starts"] = der.startsToday;
  de["defrosts"] = der.defrostsToday;
  de["defrost_min"] = der.defrostSecToday / 60;
  de["defrost"] = der.defrost;
  de["defrost_src"] = der.defrostSrc ? "vraag_cv" : "koudemiddel";
  de["defrost_last_s"] = der.lastDefrostSec;
  de["runs"] = der.runsToday;
  de["run_min_today"] = der.runSecToday / 60;
  de["run_avg_min"] = der.runsToday ? der.runSecToday / der.runsToday / 60.0f : 0;
  de["run_shortest_min"] = der.runMinSec / 60;
  de["run_longest_min"] = der.runMaxSec / 60;
  de["run_last_min"] = der.lastRunSec / 60;
  de["run_now_min"] = der.curRunSec / 60;
  putF(de, "load_avg", der.loadAvgToday, 0);
  putF(de, "tot_cv", der.totCv, 1);
  putF(de, "tot_sww", der.totSww, 1);
  putF(de, "tot_el", der.totEl, 2);
  de["heater"] = der.heater;
  de["dhw_el"] = der.dhwEl;
  putF(de, "heater_kwh", der.heaterKwhToday, 2);
  de["boost"] = der.boost;
  de["emergency"] = der.emergency;
  de["starts_loria"] = der.startsFromLoria;
  d["cop_on"] = cfg.copEnabled;
  { String c; ctlJson(c, false); d["ctl"] = serialized(c); }
  {
    JsonObject in = d["inputs"].to<JsonObject>();
    uint32_t ms = millis();
    auto age = [&](const char *k, uint32_t at) { if (at) in[k] = (int) ((ms - at) / 1000); else in[k] = nullptr; };
    age("net", inputAt.net); age("prices", inputAt.prices); age("room_min", inputAt.roomMin); age("room_max", inputAt.roomMax);
    age("elec", inputAt.elec); age("energy", inputAt.energy);
    putF(in, "elec_w", der.pEl, 0);
    putF(in, "room_min_v", bsInfo.roomMin, 1); putF(in, "room_max_v", bsInfo.roomMax, 1);
    in["ext_control"] = cfg.extControl;
  }
  d["el_src"] = der.elSrc;
  d["today"] = serialized(todayJson());
  d["alerts"] = serialized(alertsJson());
  d["scop"] = serialized(scopJson());
  d["fault"] = faultActive();
  anomJson(d["anom"].to<JsonObject>());
  JsonObject s = d["sys"].to<JsonObject>();
  s["version"] = LORIBUS_VERSION;
  s["ota"] = otaStatus();
  s["uptime"] = millis() / 1000;
  s["ip"] = wifiOk() ? WiFi.localIP().toString() : (ap ? WiFi.softAPIP().toString() : String(""));
  s["ssid"] = wifiOk() ? WiFi.SSID() : String("");
  s["rssi"] = wifiOk() ? WiFi.RSSI() : 0;
  s["ap"] = ap;
  s["mqtt"] = (bool) mqttConnected;
  s["mqtt_on"] = cfg.mqttEnabled;
  s["discovery"] = cfg.discovery;
  putF(s, "usb", usbVolt(), 2);
  s["heap"] = ESP.getFreeHeap();
  s["psram"] = ESP.getFreePsram();
  s["time_ok"] = historyTimeValid();
  s["days"] = (uint32_t) historyDayCount();
  JsonObject b = s["bus"].to<JsonObject>();
  b["req"] = busStats.req; b["ok"] = busStats.ok; b["timeout"] = busStats.timeout;
  b["crc"] = busStats.crc; b["exc"] = busStats.exc; b["rounds"] = busStats.rounds;
  JsonArray w = d["watch"].to<JsonArray>();
  for (size_t i = 0; i < cfg.watch.size() && i < watchVals.size(); i++) {
    JsonObject o = w.add<JsonObject>();
    char c[8];
    snprintf(c, sizeof c, "%06lX", (unsigned long) cfg.watch[i]);
    o["code"] = c;
    o["raw"] = watchVals[i].okAt ? fmtHex(watchVals[i].raw, watchVals[i].len) : String("");
    o["err"] = watchVals[i].err;
    o["exc"] = watchVals[i].exc;
  }
  String out;
  serializeJson(d, out);
  return out;
}
