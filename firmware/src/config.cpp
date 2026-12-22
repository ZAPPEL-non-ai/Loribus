// Instellingen in /config.json op LittleFS
#include "loribus.h"
#include <LittleFS.h>
#include <ArduinoJson.h>

Config cfg;
static const char *CFG_FILE = "/config.json";

static uint16_t hhmm(JsonVariant v, uint16_t def) {
  int h, m;
  if (sscanf(v.as<const char *>(), "%d:%d", &h, &m) == 2 && h >= 0 && h < 24 && m >= 0 && m < 60) return h * 60 + m;
  return def;
}

static void fromDoc(JsonDocument &d) {
  if (d["wifi_ssid"].is<const char *>()) cfg.wifiSsid = d["wifi_ssid"].as<String>();
  if (d["wifi_pass"].is<const char *>()) cfg.wifiPass = d["wifi_pass"].as<String>();
  if (d["hostname"].is<const char *>()) cfg.hostname = d["hostname"].as<String>();
  if (d["ap_pass"].is<const char *>()) cfg.apPass = d["ap_pass"].as<String>();
  if (d["mqtt_enabled"].is<bool>()) cfg.mqttEnabled = d["mqtt_enabled"];
  if (d["mqtt_host"].is<const char *>()) cfg.mqttHost = d["mqtt_host"].as<String>();
  if (d["mqtt_port"].is<int>()) cfg.mqttPort = d["mqtt_port"];
  if (d["mqtt_user"].is<const char *>()) cfg.mqttUser = d["mqtt_user"].as<String>();
  if (d["mqtt_pass"].is<const char *>()) cfg.mqttPass = d["mqtt_pass"].as<String>();
  if (d["mqtt_prefix"].is<const char *>()) cfg.mqttPrefix = d["mqtt_prefix"].as<String>();
  if (d["elec_topic"].is<const char *>()) cfg.elecTopic = d["elec_topic"].as<String>();
  if (d["cop_enabled"].is<bool>()) cfg.copEnabled = d["cop_enabled"];
  if (d["leg_auto"].is<bool>()) cfg.legAuto = d["leg_auto"];
  if (d["anom_on"].is<bool>()) cfg.anomOn = d["anom_on"];
  if (d["elec_unit"].is<const char *>()) cfg.elecKw = d["elec_unit"].as<String>() == "kW";
  if (d["energy_topic"].is<const char *>()) cfg.energyTopic = d["energy_topic"].as<String>();
  if (d["loria_addr"].is<int>()) cfg.loriaAddr = constrain((int) d["loria_addr"], 1, 247);
  if (d["poll_s"].is<int>()) cfg.pollSeconds = constrain((int) d["poll_s"], 5, 300);
  if (d["leds"].is<bool>()) cfg.leds = d["leds"];
  if (d["web_user"].is<const char *>()) cfg.webUser = d["web_user"].as<String>();
  if (d["web_pass"].is<const char *>()) cfg.webPass = d["web_pass"].as<String>();
  if (d["tz"].is<const char *>()) cfg.tz = d["tz"].as<String>();
  if (d["ntp"].is<const char *>()) cfg.ntp = d["ntp"].as<String>();
  if (d["discovery"].is<bool>()) cfg.discovery = d["discovery"];
  if (d["discovery_prefix"].is<const char *>()) cfg.discoveryPrefix = d["discovery_prefix"].as<String>();
  if (d["led_night"].is<bool>()) cfg.ledNight = d["led_night"];
  if (d["led_night_from"].is<const char *>()) cfg.ledNightFrom = hhmm(d["led_night_from"], cfg.ledNightFrom);
  if (d["led_night_to"].is<const char *>()) cfg.ledNightTo = hhmm(d["led_night_to"], cfg.ledNightTo);
  if (d["al_offline_min"].is<int>()) cfg.alOfflineMin = constrain((int) d["al_offline_min"], 0, 1440);
  if (d["al_dhw_min"].is<float>()) cfg.alDhwMin = constrain((float) d["al_dhw_min"], 0.0f, 70.0f);
  if (d["al_starts_max"].is<int>()) cfg.alStartsMax = constrain((int) d["al_starts_max"], 0, 500);
  if (d["al_defrost_max"].is<int>()) cfg.alDefrostMax = constrain((int) d["al_defrost_max"], 0, 255);
  if (d["al_clock_min"].is<int>()) cfg.alClockMin = constrain((int) d["al_clock_min"], 0, 120);
  if (d["al_supply_max"].is<float>()) cfg.alSupplyMax = constrain((float) d["al_supply_max"], 0.0f, 80.0f);
  auto putFl = [&](const char *k, float &v, float lo, float hi) { if (d[k].is<float>() || d[k].is<int>()) v = constrain(d[k].as<float>(), lo, hi); };
  auto putU = [&](const char *k, uint16_t &v, int lo, int hi) { if (d[k].is<int>()) v = constrain((int) d[k], lo, hi); };
  putFl("cop_est_factor", cfg.copEstFactor, 0.3f, 0.7f);
  putFl("al_sup_cv_margin", cfg.alSupCvMargin, 0, 20); putFl("al_sup_dhw", cfg.alSupDhw, 0, 80);
  if (d["pz_auto"].is<bool>()) cfg.pzAuto = d["pz_auto"];
  if (d["pz_mode"].is<const char *>()) cfg.pzMode = String(d["pz_mode"].as<const char *>()) == "vast" ? 0 : 1;
  else if (d["pz_mode"].is<int>()) cfg.pzMode = d["pz_mode"].as<int>() ? 1 : 0;
  if (d["pz_price"].is<bool>()) cfg.pzPrice = d["pz_price"];
  if (d["pz_sun"].is<bool>()) cfg.pzSun = d["pz_sun"];
  putU("pz_min_run", cfg.pzMinRun, 5, 120); putU("pz_off", cfg.pzOff, 5, 120); putU("pz_max", cfg.pzMax, 10, 240);
  putU("pz_day_max", cfg.pzDayMax, 30, 1440); putFl("pz_tmin", cfg.pzTMin, -15, 15);
  putU("pz_price_off", cfg.pzPriceOff, 5, 120); putU("pz_sun_w", cfg.pzSunW, 100, 6000);
  putFl("bs_base", cfg.bsBase, 18, 22);
  putFl("pz_room_min", cfg.pzRoomMin, 15, 22);
  // vervallen blokstook/zonneboost/dynamisch tarief: stond een ervan aan (oude config), dan één keer het basissetpoint terug
  if ((d["bs_enabled"] | false) || (d["sl_sun"] | false) || (d["sl_price"] | false)) cfg.bsLegacyWasOn = true;
  if (d["watch"].is<JsonArray>()) {
    cfg.watch.clear();
    for (JsonVariant v : d["watch"].as<JsonArray>()) {
      uint32_t c = strtoul(v.as<String>().c_str(), nullptr, 16) & 0xFFFFFF;
      if (c && cfg.watch.size() < 32) cfg.watch.push_back(c);
    }
  }
  if (d["watch_fmt"].is<JsonObjectConst>()) {
    String f;
    serializeJson(d["watch_fmt"], f);
    if (f.length() <= 4096) cfg.watchFmt = f;
  }
  putU("wr_page_max", cfg.wrPageMax, 1, 200);
  putU("wr_rem_min", cfg.wrRemMin, 0, 240);
  if (d["ext_control"].is<bool>()) cfg.extControl = d["ext_control"];
}

bool configLoad() {
  File f = LittleFS.open(CFG_FILE, "r");
  if (!f) { logf('W', "config", "Geen config.json, standaardinstellingen"); return false; }
  JsonDocument d;
  DeserializationError e = deserializeJson(d, f);
  f.close();
  if (e) { logf('E', "config", "config.json onleesbaar: %s", e.c_str()); return false; }
  uint16_t before = d["wr_page_max"] | 0;
  fromDoc(d);
  if (before == 24) { cfg.wrPageMax = 10; logf('I', "config", "Max. schrijfacties per pagina van 24 naar 10 (nieuwe standaard, 20+ jaar levensduur)"); }
  if (cfg.bsLegacyWasOn) logf('W', "config", "Blokstook/zonneboost/dynamisch tarief stonden aan; vervallen in 1.13 (EEPROM-slijtage). Basissetpoint wordt teruggezet.");
  return true;
}

void configToJson(String &out, bool withSecrets) {
  JsonDocument d;
  d["wifi_ssid"] = cfg.wifiSsid;
  d["wifi_pass"] = withSecrets ? cfg.wifiPass : (cfg.wifiPass.length() ? "********" : "");
  d["hostname"] = cfg.hostname;
  d["ap_pass"] = withSecrets ? cfg.apPass : "********";
  d["mqtt_enabled"] = cfg.mqttEnabled;
  d["mqtt_host"] = cfg.mqttHost;
  d["mqtt_port"] = cfg.mqttPort;
  d["mqtt_user"] = cfg.mqttUser;
  d["mqtt_pass"] = withSecrets ? cfg.mqttPass : (cfg.mqttPass.length() ? "********" : "");
  d["mqtt_prefix"] = cfg.mqttPrefix;
  d["elec_topic"] = cfg.elecTopic;
  d["cop_enabled"] = cfg.copEnabled;
  d["leg_auto"] = cfg.legAuto;
  d["anom_on"] = cfg.anomOn;
  d["cop_est_factor"] = cfg.copEstFactor;
  d["elec_unit"] = cfg.elecKw ? "kW" : "W";
  d["energy_topic"] = cfg.energyTopic;
  d["loria_addr"] = cfg.loriaAddr;
  d["poll_s"] = cfg.pollSeconds;
  d["leds"] = cfg.leds;
  d["web_user"] = cfg.webUser;
  d["web_pass"] = withSecrets ? cfg.webPass : (cfg.webPass.length() ? "********" : "");
  d["tz"] = cfg.tz;
  d["ntp"] = cfg.ntp;
  d["discovery"] = cfg.discovery;
  d["discovery_prefix"] = cfg.discoveryPrefix;
  d["led_night"] = cfg.ledNight;
  char t[8];
  snprintf(t, sizeof t, "%02u:%02u", cfg.ledNightFrom / 60, cfg.ledNightFrom % 60);
  d["led_night_from"] = t;
  snprintf(t, sizeof t, "%02u:%02u", cfg.ledNightTo / 60, cfg.ledNightTo % 60);
  d["led_night_to"] = t;
  d["al_offline_min"] = cfg.alOfflineMin;
  d["al_dhw_min"] = cfg.alDhwMin;
  d["al_starts_max"] = cfg.alStartsMax;
  d["al_defrost_max"] = cfg.alDefrostMax;
  d["al_clock_min"] = cfg.alClockMin;
  d["al_sup_cv_margin"] = cfg.alSupCvMargin; d["al_sup_dhw"] = cfg.alSupDhw;
  d["pz_auto"] = cfg.pzAuto; d["pz_mode"] = cfg.pzMode == 1 ? "lerend" : "vast"; d["pz_price"] = cfg.pzPrice; d["pz_sun"] = cfg.pzSun;
  d["pz_min_run"] = cfg.pzMinRun; d["pz_off"] = cfg.pzOff; d["pz_max"] = cfg.pzMax; d["pz_day_max"] = cfg.pzDayMax;
  d["pz_tmin"] = cfg.pzTMin; d["pz_price_off"] = cfg.pzPriceOff; d["pz_sun_w"] = cfg.pzSunW;
  d["bs_base"] = cfg.bsBase; d["pz_room_min"] = cfg.pzRoomMin;
  JsonArray w = d["watch"].to<JsonArray>();
  for (uint32_t c : cfg.watch) { char b[8]; snprintf(b, sizeof b, "%06lX", (unsigned long) c); w.add(b); }
  d["watch_fmt"] = serialized(cfg.watchFmt.length() ? cfg.watchFmt : String("{}"));
  d["wr_page_max"] = cfg.wrPageMax;
  d["wr_rem_min"] = cfg.wrRemMin;
  d["ext_control"] = cfg.extControl;
  serializeJson(d, out);
}

bool configSave() {
  String s;
  configToJson(s, true);
  File f = LittleFS.open("/config.tmp", "w");
  if (!f) return false;
  f.print(s);
  f.close();
  LittleFS.remove(CFG_FILE);
  return LittleFS.rename("/config.tmp", CFG_FILE);
}

// Wijzigingen uit de webpagina; "********" laat het bestaande wachtwoord staan
bool configFromJson(const String &json, String &err) {
  JsonDocument d;
  if (deserializeJson(d, json)) { err = "Ongeldige JSON"; return false; }
  for (const char *k : {"wifi_pass", "ap_pass", "mqtt_pass", "web_pass"})
    if (d[k].is<const char *>() && d[k].as<String>() == "********") d.remove(k);
  if (d["ap_pass"].is<const char *>() && d["ap_pass"].as<String>().length() < 8) { err = "Wachtwoord noodnetwerk: minimaal 8 tekens"; return false; }
  if (d["hostname"].is<const char *>()) {
    String h = d["hostname"].as<String>();
    if (h.isEmpty() || h.length() > 31) { err = "Apparaatnaam: 1 tot 31 tekens"; return false; }
    for (char c : h) if (!isalnum((unsigned char) c) && c != '-') { err = "Apparaatnaam: alleen letters, cijfers en -"; return false; }
  }
  fromDoc(d);
  if (!configSave()) { err = "Opslaan mislukt"; return false; }
  return true;
}

void configFactoryReset() {
  LittleFS.remove(CFG_FILE);
  logf('W', "config", "Fabrieksinstellingen: config.json gewist (historie blijft bewaard)");
}
