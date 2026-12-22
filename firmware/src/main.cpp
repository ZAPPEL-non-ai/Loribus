// Loribus – eigen firmware voor de Loria Duo-uitlezing
// Print V24b: ESP32-S3-WROOM-1-N16R8, CA-IS2092W (geïsoleerde RS485), USB-C-voeding
//
// Taken:  bustaak (kern 1, prio 3)  – vraagt de Loria uit, nooit opgehouden door netwerk of webpagina
//         MQTT-taak (kern 0)        – broker verbinden en publiceren; een trage broker remt niets af
//         webserver (AsyncTCP)      – webpagina, API en live-verbinding
//         hoofdlus                  – afgeleide waarden, historie, meldingen, LED's, WiFi
#include "loribus.h"
#include <LittleFS.h>
#include <esp_task_wdt.h>

volatile bool rebootRequested = false;
uint32_t rebootAt = 0;

// 1.18.17: opname en geheugendump zijn verwijderd; hun bestanden (/rec.csv, /dumps/*) eenmalig opruimen
static void removeResearchFiles() {
  size_t n = 0;
  if (LittleFS.exists("/rec.csv") && LittleFS.remove("/rec.csv")) n++;
  File dir = LittleFS.open("/dumps");
  if (dir && dir.isDirectory()) {
    std::vector<String> names;
    for (File f = dir.openNextFile(); f; f = dir.openNextFile()) { names.push_back(String("/dumps/") + f.name()); f.close(); }
    dir.close();
    for (auto &p : names) if (LittleFS.remove(p)) n++;
    LittleFS.rmdir("/dumps");
  }
  if (n) logf('I', "main", "%u oude onderzoeksbestanden (opname, dumps) verwijderd", (unsigned) n);
}

void setup() {
  Serial.begin(115200);
  logInit();
  ledsBegin();
  logf('I', "main", "Loribus %s start (reset-reden %d)", LORIBUS_VERSION, (int) esp_reset_reason());
  if (!LittleFS.begin(true)) logf('E', "main", "LittleFS kon niet starten");
  else logf('I', "main", "Opslag: %u kB gebruikt van %u kB", (unsigned) (LittleFS.usedBytes() / 1024), (unsigned) (LittleFS.totalBytes() / 1024));
  removeResearchFiles();
  configLoad();
  wrBegin();
  otaCheckBoot();
  derivedLoad();
  historyBegin();
  anomBegin();
  ctlBegin();
  netBegin();
  webBegin();
  loriaBegin();
  esp_task_wdt_config_t wdt = {.timeout_ms = 30000, .idle_core_mask = 0, .trigger_panic = true};
  if (esp_task_wdt_reconfigure(&wdt) != ESP_OK) esp_task_wdt_init(&wdt);
  esp_task_wdt_add(nullptr);
}

void loop() {
  esp_task_wdt_reset();
  uint32_t now = millis();
  derivedApplyPending();

  static uint32_t seenRounds = 0;
  uint32_t r = roundsDone.load();
  if (r != seenRounds) {             // nieuwe pollronde klaar
    seenRounds = r;
    derivedUpdate();
    bsStep();
    pzStep();
    alertsUpdate();
    if (!otaActive) {                // tijdens een firmware-upload geen MQTT en live-updates
      mqttRequestPublish();
      wsBroadcast(stateJson());
    }
  }

  netLoop();
  webLoop();
  expertLoop();
  ctlLoop();
  anomLoop();
  ledsLoop();
  static uint32_t lastSec = 0, lastMin = 0;
  if (now - lastSec >= 1000) {
    lastSec = now;
    historyLoop();
    otaHealthLoop();
  }
  if (now - lastMin >= 60000) {
    lastMin = now;
    alertsUpdate();
  }
  if (rebootRequested && (int32_t) (millis() - rebootAt) >= 0) {
    logf('I', "main", "Herstarten...");
    otaBeforeReboot();
    historyFlush();
    pzSave();
    LittleFS.end();
    delay(100);
    ESP.restart();
  }
  delay(2);
}
