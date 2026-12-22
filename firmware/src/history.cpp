// Historie: dagtotalen voor jaren (/days.bin, 48 bytes per dag) en 14 dagen 5-minuutwaarden (/recent.bin)
#include "loribus.h"
#include <LittleFS.h>
#include <time.h>

Sample *recent = nullptr;
size_t recentHead = 0, recentCount = 0;

struct Today {
  uint32_t magic = 0x4C42544F;   // "LBTO"
  uint32_t ymd = 0;
  double startCv = 0, startSww = 0, startEl = 0;
  double tOutSum = 0, tSupSum = 0, tDhwSum = 0;
  float tOutMin = NAN, tOutMax = NAN;
  uint16_t nOut = 0, nSup = 0, nDhw = 0;
  uint16_t compMin = 0, swwMin = 0, samples = 0;
  // 1.18.6, achteraan zodat een today.bin van vóór de update (80 bytes) nog past
  double elEst = 0;                  // geschat elektrisch verbruik vandaag (kWh)
  float lastPElEst = NAN;            // laatste geschatte elektrische vermogen (kW), voor ontdooiminuten
  float heaterPrev = -1;             // vorige stand van de Loria-teller bijverwarming vandaag (kWh)
  uint16_t measMin = 0;              // compressorminuten met een verse stroommeting
};
static_assert(offsetof(Today, elEst) == 80, "Today: nieuwe velden moeten achter de oude 80 bytes staan");
static Today today;
static DayRec yest{};          // laatst afgesloten dag (voor "gisteren" op het overzicht)
static uint32_t lastMinuteAt = 0, lastSampleSlot = 0, lastSaveAt = 0;
static bool started = false;
static const char *DAYS = "/days.bin", *RECENT = "/recent.bin", *TODAY = "/today.bin";

bool historyTimeValid() { return time(nullptr) > 1704067200; }   // na 1-1-2024

static uint32_t ymdNow() {
  time_t t = time(nullptr);
  struct tm tm;
  localtime_r(&t, &tm);
  return (tm.tm_year + 1900) * 10000 + (tm.tm_mon + 1) * 100 + tm.tm_mday;
}

size_t historyDayCount() {
  File f = LittleFS.open(DAYS, "r");
  if (!f) return 0;
  size_t n = f.size() / sizeof(DayRec);
  f.close();
  return n;
}

static void saveToday() {
  File f = LittleFS.open(TODAY, "w");
  if (f) { f.write((const uint8_t *) &today, sizeof today); f.close(); }
}

static void saveRecent() {
  if (!recent) return;
  File f = LittleFS.open("/recent.tmp", "w");
  if (!f) return;
  uint32_t hdr[3] = {0x4C425243, (uint32_t) recentHead, (uint32_t) recentCount};
  f.write((const uint8_t *) hdr, sizeof hdr);
  f.write((const uint8_t *) recent, RECENT_N * sizeof(Sample));
  f.close();
  LittleFS.remove(RECENT);
  LittleFS.rename("/recent.tmp", RECENT);
}

static void loadRecent() {
  File f = LittleFS.open(RECENT, "r");
  if (!f) return;
  uint32_t hdr[3];
  if (f.read((uint8_t *) hdr, sizeof hdr) == sizeof hdr && hdr[0] == 0x4C425243 && hdr[1] < RECENT_N && hdr[2] <= RECENT_N &&
      f.size() == sizeof hdr + RECENT_N * sizeof(Sample)) {
    f.read((uint8_t *) recent, RECENT_N * sizeof(Sample));
    recentHead = hdr[1];
    recentCount = hdr[2];
  }
  f.close();
}

static void startDay(uint32_t ymd) {
  today = Today();
  today.ymd = ymd;
  today.startCv = der.totCv;
  today.startSww = der.totSww;
  today.startEl = der.totEl;
}

// ---------------------------------------------------------------- 1.18.15: SCOP uit de opgeslagen dagen
// Stookseizoen vanaf 1 september. Alleen afgesloten dagen met een elektrisch verbruik (gemeten of geschat, bit1) tellen mee;
// warmte en stroom komen dan uit dezelfde dagen.
struct ScopWin { double cv = 0, sww = 0, el = 0; uint16_t n = 0, meas = 0; uint32_t from = 0; };
static ScopWin scopS, scop30, scop7;
static uint32_t scopSeq_ = 0;
uint32_t scopSeq() { return scopSeq_; }

static int32_t dayNum(uint32_t ymd) {          // dagnummer (H. Hinnant, days_from_civil)
  int y = ymd / 10000, m = ymd / 100 % 100, d = ymd % 100;
  y -= m <= 2;
  int era = (y >= 0 ? y : y - 399) / 400;
  int yoe = y - era * 400;
  int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + doe - 719468;
}

static void scopAdd(ScopWin &w, const DayRec &r) {
  w.cv += r.heatCv; w.sww += r.heatSww; w.el += r.elec; w.n++;
  if (!(r.flags & 2)) w.meas++;
  if (!w.from || r.ymd < w.from) w.from = r.ymd;
}

static void scopCompute() {
  if (!historyTimeValid()) return;
  scopS = ScopWin(); scop30 = ScopWin(); scop7 = ScopWin();
  uint32_t ymd = ymdNow();
  int32_t now = dayNum(ymd);
  int y = ymd / 10000, m = ymd / 100 % 100;
  uint32_t seasonFrom = (uint32_t) (m >= 9 ? y : y - 1) * 10000 + 901;
  File f = LittleFS.open(DAYS, "r");
  if (f) {
    DayRec r;
    while (f.read((uint8_t *) &r, sizeof r) == sizeof r) {
      if (r.ymd < 20200101 || r.ymd >= ymd || !(r.elec > 0.05f) || isnan(r.heatCv) || isnan(r.heatSww)) continue;
      int32_t age = now - dayNum(r.ymd);    // 1 = gisteren
      if (r.ymd >= seasonFrom) scopAdd(scopS, r);
      if (age <= 30) scopAdd(scop30, r);
      if (age <= 7) scopAdd(scop7, r);
    }
    f.close();
  }
  scopSeq_++;
  if (scopS.n) logf('I', "historie", "SCOP seizoen %.2f over %u dagen (%u gemeten)", (scopS.cv + scopS.sww) / scopS.el, scopS.n, scopS.meas);
}

float scopValue(int win) {
  const ScopWin &w = win == 0 ? scopS : win == 30 ? scop30 : scop7;
  return w.n && w.el > 0.05 ? (float) ((w.cv + w.sww) / w.el) : NAN;
}
uint16_t scopMeasDays() { return scopS.meas; }
uint16_t scopDays() { return scopS.n; }

static void scopWinJson(String &s, const char *k, const ScopWin &w) {
  char b[200];
  if (!w.n || !(w.el > 0.05)) { snprintf(b, sizeof b, "\"%s\":null", k); s += b; return; }
  snprintf(b, sizeof b, "\"%s\":{\"v\":%.2f,\"n\":%u,\"meas\":%u,\"from\":%lu,\"cv\":%.1f,\"sww\":%.1f,\"el\":%.1f}",
           k, (w.cv + w.sww) / w.el, w.n, w.meas, (unsigned long) w.from, w.cv, w.sww, w.el);
  s += b;
}

String scopJson() {
  String s = "{";
  scopWinJson(s, "season", scopS); s += ',';
  scopWinJson(s, "d30", scop30); s += ',';
  scopWinJson(s, "d7", scop7);
  return s + "}";
}

static void closeDay(bool incomplete) {
  if (!today.ymd) return;
  DayRec r{};
  r.ymd = today.ymd;
  r.heatCv = max(0.0, der.totCv - today.startCv);
  r.heatSww = max(0.0, der.totSww - today.startSww);
  r.elec = max(0.0, der.totEl - today.startEl);
  r.tOutAvg = today.nOut ? today.tOutSum / today.nOut : NAN;
  r.tOutMin = today.tOutMin;
  r.tOutMax = today.tOutMax;
  r.tSupAvg = today.nSup ? today.tSupSum / today.nSup : NAN;
  r.tDhwAvg = today.nDhw ? today.tDhwSum / today.nDhw : NAN;
  r.starts = der.startsToday;
  r.compMin = today.compMin;
  r.swwMin = today.swwMin;
  r.samples = today.samples;
  r.flags = (incomplete || today.samples < 1300) ? 1 : 0;
  // gemeten als de stroommeting minstens 90 % van de compressorminuten vers was; anders de schatting (bit1)
  bool meas = r.elec > 0.05f && (today.compMin == 0 || today.measMin * 10 >= today.compMin * 9);
  if (!meas && today.elEst > 0) { r.elec = today.elEst; r.flags |= 2; }
  r.defrosts = der.defrostsToday;
  r.defrostMin = (uint8_t) min(255, der.defrostSecToday / 60);
  File f = LittleFS.open(DAYS, "a");
  if (f) { f.write((const uint8_t *) &r, sizeof r); f.close(); }
  yest = r;
  logf('I', "historie", "Dag %lu afgesloten: CV %.1f kWh, tapwater %.1f kWh, elektrisch %.1f kWh, %u starts",
       (unsigned long) r.ymd, r.heatCv, r.heatSww, r.elec, r.starts);
  char js[200];
  snprintf(js, sizeof js, "{\"datum\":%lu,\"warmte_cv\":%.2f,\"warmte_tapwater\":%.2f,\"elektrisch\":%.2f,\"buiten_gem\":%.1f,\"starts\":%u,\"ontdooien\":%u}",
           (unsigned long) r.ymd, r.heatCv, r.heatSww, r.elec, isnan(r.tOutAvg) ? 0.0f : r.tOutAvg, r.starts, r.defrosts);
  mqttPublishDay(js);
  derivedNewDay();
  scopCompute();
  anomNewDay();
}

void historyBegin() {
  recent = (Sample *) ps_calloc(RECENT_N, sizeof(Sample));
  if (!recent) logf('E', "historie", "Geen PSRAM voor 5-minuutwaarden");
  else loadRecent();
  File fd = LittleFS.open(DAYS, "r");
  if (fd) {
    if (fd.size() >= sizeof(DayRec) && fd.seek(fd.size() / sizeof(DayRec) * sizeof(DayRec) - sizeof(DayRec)))
      fd.read((uint8_t *) &yest, sizeof yest);
    fd.close();
  }
  File f = LittleFS.open(TODAY, "r");
  if (f) {
    Today t;
    size_t n = f.read((uint8_t *) &t, sizeof t);
    if ((n == sizeof t || n == offsetof(Today, elEst)) && t.magic == 0x4C42544F) today = t;   // 80 bytes = van vóór 1.18.6
    f.close();
  }
  logf('I', "historie", "%u dagen opgeslagen, %u recente metingen", (unsigned) historyDayCount(), (unsigned) recentCount);
  wtBegin();
}

// Totaalteller lager dan de stand van middernacht (bijv. na wissen van het geheugen bij herflashen):
// beginstand van vandaag opnieuw bepalen met de dagteller van de Loria, zodat "vandaag" weer klopt.
static void healStart(double tot, double &start, const char *reg, const char *naam) {
  if (tot + 0.05 >= start) return;
  float day = reg ? rv(reg) : NAN;
  double nieuw = tot - (isnan(day) || day < 0 ? 0.0 : day);
  logf('W', "historie", "%s: totaal (%.1f) lager dan stand van middernacht (%.1f); beginstand hersteld", naam, tot, start);
  start = nieuw;
}

void historyLoop() {
  wtLoop();
  if (!historyTimeValid()) return;
  if (today.ymd) {
    healStart(der.totCv, today.startCv, "warmte_cv_dag", "Warmte CV");
    healStart(der.totSww, today.startSww, "warmte_sww_dag", "Warmte tapwater");
    healStart(der.totEl, today.startEl, nullptr, "Elektrisch");
  }
  uint32_t ymd = ymdNow();
  if (!started) {                 // eerste geldige tijd na het opstarten
    started = true;
    if (today.ymd && today.ymd != ymd) closeDay(true);       // apparaat stond uit rond middernacht
    if (today.ymd != ymd) startDay(ymd);
    lastMinuteAt = millis();
    scopCompute();
  }
  if (ymd != today.ymd) {
    closeDay(false);
    startDay(ymd);
    saveToday();
  }
  uint32_t now = millis();
  if (now - lastMinuteAt >= 60000) {
    lastMinuteAt = now;
    if (loriaOnline) {
      float o = rv("buiten"), s = rv("aanvoer"), d = rv("tapwater");
      if (!isnan(o)) {
        today.tOutSum += o; today.nOut++;
        if (isnan(today.tOutMin) || o < today.tOutMin) today.tOutMin = o;
        if (isnan(today.tOutMax) || o > today.tOutMax) today.tOutMax = o;
      }
      if (!isnan(s)) { today.tSupSum += s; today.nSup++; }
      if (!isnan(d)) { today.tDhwSum += d; today.nDhw++; }
      if (der.comp) today.compMin++;
      if (der.sww) today.swwMin++;
      today.samples++;
      // elektrisch verbruik schatten (1.18.6): warmtepomp = warmte ÷ geschatte COP; tijdens ontdooien het laatste
      // geschatte vermogen; het element via de eigen teller van de Loria (COP 1). Element aan: geen warmtepompdeel.
      if (der.comp && !isnan(der.pEl)) today.measMin++;
      // 1.18.11: het element tapwater (87 F68A) meldt de Loria als 44 × 36 W tapwatervermogen; dat deel telt met COP 1,
      // alleen de rest is warmtepompwarmte.
      const float EL_SWW_KW = 44 * 0.036f;
      float pThHp = der.pTh;
      if (der.dhwEl && der.pThSrc == 1 && !isnan(pThHp)) pThHp = max(0.0f, pThHp - EL_SWW_KW);
      if (der.dhwEl) today.elEst += EL_SWW_KW / 60.0;
      if (!der.heater) {
        if (der.comp && der.defrost) { if (!isnan(today.lastPElEst)) today.elEst += today.lastPElEst / 60.0; }
        else if (der.comp && !isnan(der.copEst) && !isnan(pThHp) && pThHp > 0) {
          float pe = pThHp / der.copEst;
          today.lastPElEst = pe;
          today.elEst += pe / 60.0;
        }
      }
      float hk = der.heaterKwhToday;
      if (!isnan(hk)) {
        if (today.heaterPrev >= 0 && hk > today.heaterPrev && hk - today.heaterPrev < 10) today.elEst += hk - today.heaterPrev;
        today.heaterPrev = hk;                         // lager = dagteller van de Loria op nul gezet
      }
    }
  }
  // 5-minuutwaarde, op hele 5 minuten
  time_t t = time(nullptr);
  uint32_t slot = t / 300;
  if (slot != lastSampleSlot && recent) {
    lastSampleSlot = slot;
    auto i16 = [](float v) -> int16_t { return isnan(v) ? INT16_MIN : (int16_t) lroundf(v * 10); };
    Sample &sm = recent[recentHead];
    sm.t = slot * 300;
    sm.sup = i16(rv("aanvoer"));
    sm.ret = i16(rv("retour"));
    sm.dhw = i16(rv("tapwater"));
    sm.out = i16(rv("buiten"));
    sm.target = i16(rv("aanvoerdoel"));
    float q = rv("debiet");
    sm.flow = isnan(q) ? 0xFFFF : (uint16_t) lroundf(q * 10);
    sm.pTh = isnan(der.pTh) ? INT16_MIN : (int16_t) lroundf(der.pTh * 1000);
    sm.pEl = isnan(der.pEl) ? -1 : (int16_t) min(32000.0f, der.pEl);
    float f = rv("fase"), st = rv("compressor_stap");
    sm.fase = isnan(f) ? 0 : (uint8_t) f;
    sm.stap = isnan(st) ? 0 : (uint8_t) st;
    sm.defrost = der.defrost ? 1 : 0;
    sm.bs = bsSampleByte();
    recentHead = (recentHead + 1) % RECENT_N;
    if (recentCount < RECENT_N) recentCount++;
  }
  if (now - lastSaveAt > 60UL * 60 * 1000) {   // elk uur naar flash
    lastSaveAt = now;
    saveRecent();
    saveToday();
    derivedSave();
  }
}

static uint32_t ymdYesterday() {
  time_t t = time(nullptr);
  struct tm tm;
  localtime_r(&t, &tm);
  tm.tm_mday -= 1;
  tm.tm_hour = 12;
  mktime(&tm);              // normaliseert (maand-/jaargrens)
  return (tm.tm_year + 1900) * 10000 + (tm.tm_mon + 1) * 100 + tm.tm_mday;
}

// Warmte vandaag: de Loria houdt zelf een dagteller bij (0,1 kWh); die is leidend zolang de Loria antwoordt.
// 1.18.15: na een herstart van de Loria (stroom eraf) begint haar dagteller weer bij 0, terwijl de eigen telling van
// Loribus (totaal min de stand van middernacht) gewoon doorloopt. Ligt de Loria-teller duidelijk lager, dan telt die van Loribus.
static double todayHeat(float loriaDay, double fromTotals) {
  fromTotals = max(0.0, fromTotals);
  if (loriaOnline && !isnan(loriaDay) && loriaDay >= 0 && loriaDay < 300 && loriaDay + 0.3 >= fromTotals) return loriaDay;
  return fromTotals;
}

String todayJson() {
  char b[560];
  bool hasY = historyTimeValid() && yest.ymd && yest.ymd == ymdYesterday();
  char yh[16] = "null", ye[16] = "null";
  if (hasY) {
    snprintf(yh, sizeof yh, "%.2f", yest.heatCv + yest.heatSww);
    if (yest.elec > 0) snprintf(ye, sizeof ye, "%.2f", yest.elec);
  }
  snprintf(b, sizeof b,
           "{\"ymd\":%lu,\"heat_cv\":%.2f,\"heat_sww\":%.2f,\"elec\":%.2f,\"t_out_avg\":%s,\"t_out_min\":%s,\"t_out_max\":%s,"
           "\"starts\":%u,\"comp_min\":%u,\"sww_min\":%u,\"samples\":%u,\"defrosts\":%u,\"defrost_min\":%u,"
           "\"yest_heat\":%s,\"yest_elec\":%s,\"yest_elec_est\":%s,\"elec_est\":%.2f,\"elec_meas_min\":%u}",
           (unsigned long) today.ymd, todayHeat(rv("warmte_cv_dag"), der.totCv - today.startCv),
           todayHeat(rv("warmte_sww_dag"), der.totSww - today.startSww),
           max(0.0, der.totEl - today.startEl),
           today.nOut ? String(today.tOutSum / today.nOut, 1).c_str() : "null",
           isnan(today.tOutMin) ? "null" : String(today.tOutMin, 1).c_str(),
           isnan(today.tOutMax) ? "null" : String(today.tOutMax, 1).c_str(),
           der.startsToday, today.compMin, today.swwMin, today.samples, der.defrostsToday, der.defrostSecToday / 60, yh, ye,
           (hasY && (yest.flags & 2)) ? "true" : "false", today.elEst, today.measMin);
  return String(b);
}

void historyFlush() {
  anomFlush();
  wtFlush();
  saveRecent();
  saveToday();
  derivedSave();
}
