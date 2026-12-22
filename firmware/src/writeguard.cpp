// Schrijfbewaking voor alle EEPROM-schrijfacties naar de Loria (Bediening, MQTT, expert).
// - Dagteller per EEPROM-pagina van 32 bytes (XMEGA): max. cfg.wrPageMax per dag. Een woord dat over een
//   paginagrens valt, telt voor beide pagina's.
// - Rem per adres: handmatige schrijfacties (webpagina, MQTT, expert) op hetzelfde adres minstens
//   cfg.wrRemMin minuten uit elkaar. Automatische acties (terugzetten "nu opwarmen") vallen hier buiten.
// Tellers staan in /wcount.bin, zodat een herstart ze niet wist. Nieuwe dag (lokale tijd) = tellers op 0.
#include "loribus.h"
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <mutex>
#include <time.h>

static const char *WC_FILE = "/wcount.bin";
static constexpr uint32_t WC_MAGIC = 0x4C425743;   // "LBWC"
static constexpr int NPG = 16, NAD = 16;
struct WcFile {
  uint32_t magic, ymd;
  struct { uint16_t page, cnt; } pg[NPG];
  struct { uint16_t addr; uint32_t at; } last[NAD];   // laatste handmatige schrijfactie (unix-tijd)
  uint16_t total;
};
static WcFile wc = {};
static uint32_t lastMs[NAD] = {};
// levensduur: alle schrijfacties sinds 1.13 (en eerder geteld in /wcount.bin van vandaag), per jaar
static const char *LIFE_FILE = "/wlife.bin";
struct Life { uint32_t magic, total, since, year, yearCount, prevYearCount; };
static Life life = {0x4C424C46, 0, 0, 0, 0, 0};
static void lifeSave() { File f = LittleFS.open(LIFE_FILE, "w"); if (f) { f.write((const uint8_t *) &life, sizeof life); f.close(); } }                  // zelfde, in millis (als de tijd nog niet bekend is)
static std::mutex wMutex;                          // aanroepen komen uit de web-, MQTT- en hoofdtaak

static uint32_t ymdNow() {
  if (!historyTimeValid()) return 0;
  time_t t = time(nullptr);
  struct tm tm;
  localtime_r(&t, &tm);
  return (tm.tm_year + 1900) * 10000 + (tm.tm_mon + 1) * 100 + tm.tm_mday;
}

static void save() {
  File f = LittleFS.open(WC_FILE, "w");
  if (f) { f.write((const uint8_t *) &wc, sizeof wc); f.close(); }
}

static void rollDay() {
  uint32_t y = ymdNow();
  if (!y || y == wc.ymd) return;
  uint32_t keepYmd = wc.ymd;
  WcFile n = {};
  memcpy(n.last, wc.last, sizeof wc.last);   // rem blijft over middernacht heen gelden
  n.magic = WC_MAGIC;
  n.ymd = y;
  wc = n;
  if (keepYmd) save();
}

void wrBegin() {
  {
    File f = LittleFS.open(LIFE_FILE, "r");
    if (f) { Life l; if (f.read((uint8_t *) &l, sizeof l) == sizeof l && l.magic == 0x4C424C46) life = l; f.close(); }
  }
  File f = LittleFS.open(WC_FILE, "r");
  if (f) {
    WcFile t;
    if (f.read((uint8_t *) &t, sizeof t) == sizeof t && t.magic == WC_MAGIC) wc = t;
    f.close();
  }
  if (wc.magic != WC_MAGIC) { memset(&wc, 0, sizeof wc); wc.magic = WC_MAGIC; }
}

static uint16_t pageOf(uint16_t a) { return (uint16_t) ((a - 0x8000) >> 5); }
static uint16_t pageCnt(uint16_t page) {
  for (auto &p : wc.pg) if (p.cnt && p.page == page) return p.cnt;
  return 0;
}
static void pageInc(uint16_t page) {
  for (auto &p : wc.pg) if (p.cnt && p.page == page) { p.cnt++; return; }
  for (auto &p : wc.pg) if (!p.cnt) { p.page = page; p.cnt = 1; return; }
  // tabel vol (16 verschillende pagina's op één dag): de kleinste teller overschrijven is te optimistisch,
  // dus de laatste plek gebruiken en hoog houden
  wc.pg[NPG - 1].page = page;
  wc.pg[NPG - 1].cnt++;
}

int wrLeft(uint16_t addr) {
  std::lock_guard<std::mutex> lk(wMutex);
  rollDay();
  uint16_t c = max(pageCnt(pageOf(addr)), pageCnt(pageOf(addr + 1)));
  return (int) cfg.wrPageMax - (int) c;
}

bool wrCheck(uint16_t addr, bool rem, uint8_t reserve, String &err) {
  std::lock_guard<std::mutex> lk(wMutex);
  rollDay();
  if (addr < 0x8000 || addr > 0x87FE) { err = "Adres buiten het EEPROM-gebied 8000–87FF."; return false; }
  uint16_t c = max(pageCnt(pageOf(addr)), pageCnt(pageOf(addr + 1)));
  if (c >= cfg.wrPageMax + reserve) {
    char b[140];
    snprintf(b, sizeof b, "Dagmaximum bereikt: al %u schrijfacties vandaag op EEPROM-pagina %04X–%04X (max. %u). Morgen weer.",
             c, 0x8000 + pageOf(addr) * 32, 0x8000 + pageOf(addr) * 32 + 31, cfg.wrPageMax);
    err = b;
    return false;
  }
  if (rem && cfg.wrRemMin) {
    uint32_t now = time(nullptr), ms = millis();
    for (int i = 0; i < NAD; i++) {
      if (wc.last[i].addr != addr) continue;
      int32_t ago = -1;
      if (historyTimeValid() && wc.last[i].at) ago = (int32_t) (now - wc.last[i].at);
      else if (lastMs[i]) ago = (int32_t) ((ms - lastMs[i]) / 1000);
      if (ago >= 0 && ago < (int32_t) cfg.wrRemMin * 60) {
        char b[140];
        int wait = cfg.wrRemMin * 60 - ago;
        snprintf(b, sizeof b, "Schrijfrem: 87 %04X is %d min geleden al geschreven. Wacht nog %d min %02d s (instelbaar, nu %u min).",
                 addr, (int) (ago / 60), wait / 60, wait % 60, cfg.wrRemMin);
        err = b;
        return false;
      }
    }
  }
  return true;
}

void wrCountEx(uint16_t addr, bool manual) {
  std::lock_guard<std::mutex> lk(wMutex);
  rollDay();
  uint16_t p0 = pageOf(addr), p1 = pageOf(addr + 1);
  pageInc(p0);
  if (p1 != p0) pageInc(p1);
  wc.total++;
  {
    uint32_t y = ymdNow() / 10000;
    if (!life.since) life.since = historyTimeValid() ? (uint32_t) time(nullptr) : 0;
    if (y && y != life.year) { if (life.year) life.prevYearCount = life.yearCount; life.year = y; life.yearCount = 0; }
    life.total++;
    life.yearCount++;
    lifeSave();
  }
  if (manual) {
    int slot = -1, oldest = 0;
    for (int i = 0; i < NAD; i++) {
      if (wc.last[i].addr == addr) { slot = i; break; }
      if (wc.last[i].at < wc.last[oldest].at) oldest = i;
    }
    if (slot < 0) slot = oldest;
    wc.last[slot].addr = addr;
    wc.last[slot].at = historyTimeValid() ? (uint32_t) time(nullptr) : 0;
    lastMs[slot] = millis() ? millis() : 1;
  }
  save();
}
void wrStatusJson(String &out) {
  std::lock_guard<std::mutex> lk(wMutex);
  rollDay();
  JsonDocument d;
  d["ymd"] = wc.ymd;
  d["total"] = wc.total;
  d["page_max"] = cfg.wrPageMax;
  d["rem_min"] = cfg.wrRemMin;
  {
    JsonObject l = d["life"].to<JsonObject>();
    l["total"] = life.total; l["since"] = life.since; l["year"] = life.year; l["year_count"] = life.yearCount;
    l["prev_year_count"] = life.prevYearCount; l["budget_cycles"] = 50000; l["year_budget"] = 2500;
  }
  JsonArray a = d["pages"].to<JsonArray>();
  for (auto &p : wc.pg) {
    if (!p.cnt) continue;
    JsonObject o = a.add<JsonObject>();
    char b[16];
    snprintf(b, sizeof b, "%04X–%04X", 0x8000 + p.page * 32, 0x8000 + p.page * 32 + 31);
    o["range"] = b;
    o["n"] = p.cnt;
  }
  serializeJson(d, out);
}
