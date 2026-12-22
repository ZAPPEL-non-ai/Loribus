// Afwijkingsdetectie (1.18.19): Loribus leert hoe de eigen installatie zich normaal gedraagt en meldt als dat
// blijvend verandert. Alleen lezen; geen extra busverkeer (gebruikt de gewone metingen), geen schrijfacties naar de Loria.
//
//  1. Debiet per pompstand  – CV, compressor > 10 min aan, geen ontdooien. Daalt het daggemiddelde > 15 % onder het
//                             geleerde normaal: vuilfilter dicht of lucht (ruim vóór Er76 / Er 3).
//  2. Rendement             – warmteafgifte (Loria) per % compressorlast, per buitentemperatuurband van 3 K. Zakt het
//                             gemiddelde van de laatste ±7 dagen > 15 %: koudemiddel, verdamper vuil of ijs.
//  3. Ontdooien             – ontdooicycli per dag per band (uit de dagtotalen). Laatste 7 dagen > 1,5 × normaal + 2.
//
// Leren: de eerste 14 dagen alleen leren (debiet en rendement). Daarna ligt "normaal" vast; "Opnieuw leren" (na
// onderhoud, bijv. filter schoongemaakt) begint opnieuw. Ontdooien leert uit de bestaande dagtotalen (ouder dan 7 dagen).
// Toestand in /anomaly.bin (ESP-flash, 1× per uur en bij afsluiten).
#include "loribus.h"
#include <LittleFS.h>

static constexpr int NB = 9;                     // banden: < -6, -6..-3, ..., 12..15, >= 15 (°C, buiten gemiddeld)
static constexpr uint32_t LEARN_S = 14UL * 86400;
static constexpr float LIMIT = 0.85f;            // 15 % lager = afwijking
static constexpr uint32_t MIN_REF = 120;         // min. minuten voor een normaalwaarde
static constexpr uint32_t MIN_CUR = 300;         // min. minuten sinds het leren voor een oordeel
static constexpr float EW = 1.0f / 600;          // lopend gemiddelde, ±600 draaiminuten (±7 dagen bij 1,5 uur per dag)
static constexpr float EW_FLOW = 1.0f / 300;     // debiet: ±300 minuten (een paar dagen)

struct AnomState {
  uint32_t magic = 0x4C42414E;                   // "LBAN"
  uint32_t learnFrom = 0;                        // unix-tijd begin leren (0 = nog niet begonnen)
  double flowSum[5] = {}; uint32_t flowN[5] = {};          // referentie debiet per pompstand 1–4
  float flowCur[5] = {}; uint32_t flowCurN[5] = {};
  double effSum[NB] = {}; uint32_t effN[NB] = {};          // referentie kW per % last
  float effCur[NB] = {}; uint32_t effCurN[NB] = {};
};
static AnomState st;
static bool dirty = false;
static uint32_t lastSaveAt = 0, lastMinAt = 0;
static const char *FILE_A = "/anomaly.bin";

// ontdooien (berekend bij de dagafsluiting en bij het starten)
static float defRef[NB], defCur[NB];
static uint8_t defRefN[NB], defCurN[NB];

static int band(float t) {
  if (isnan(t)) return -1;
  int b = (int) floorf((t + 9.0f) / 3.0f);
  return b < 0 ? 0 : b >= NB ? NB - 1 : b;
}
static String bandTxt(int b) {
  if (b <= 0) return "onder -6 °C";
  if (b >= NB - 1) return "boven 15 °C";
  return String(b * 3 - 9) + "…" + String(b * 3 - 6) + " °C";
}
static bool learning() { return !st.learnFrom || (uint32_t) time(nullptr) - st.learnFrom < LEARN_S; }

static void save() {
  File f = LittleFS.open(FILE_A, "w");
  if (f) { f.write((const uint8_t *) &st, sizeof st); f.close(); }
  dirty = false;
  lastSaveAt = millis();
}

void anomFlush() { if (dirty) save(); }

static void defCompute() {
  for (int i = 0; i < NB; i++) { defRef[i] = defCur[i] = 0; defRefN[i] = defCurN[i] = 0; }
  if (!historyTimeValid()) return;
  time_t t = time(nullptr) - 7 * 86400;
  struct tm tm; localtime_r(&t, &tm);
  uint32_t lim = (tm.tm_year + 1900) * 10000 + (tm.tm_mon + 1) * 100 + tm.tm_mday;   // laatste 7 dagen: ymd > lim
  File f = LittleFS.open("/days.bin", "r");
  if (!f) return;
  DayRec r;
  float sRef[NB] = {}, sCur[NB] = {};
  while (f.read((uint8_t *) &r, sizeof r) == sizeof r) {
    if (r.flags & 1) continue;                  // onvolledige dag
    int b = band(r.tOutAvg);
    if (b < 0) continue;
    if (r.ymd > lim) { sCur[b] += r.defrosts; if (defCurN[b] < 255) defCurN[b]++; }
    else { sRef[b] += r.defrosts; if (defRefN[b] < 255) defRefN[b]++; }
  }
  f.close();
  for (int i = 0; i < NB; i++) {
    defRef[i] = defRefN[i] ? sRef[i] / defRefN[i] : NAN;
    defCur[i] = defCurN[i] ? sCur[i] / defCurN[i] : NAN;
  }
}

void anomBegin() {
  File f = LittleFS.open(FILE_A, "r");
  if (f) {
    AnomState t;
    if (f.read((uint8_t *) &t, sizeof t) == sizeof t && t.magic == 0x4C42414E) st = t;
    f.close();
  }
  defCompute();
}

void anomNewDay() { defCompute(); }

static volatile bool relearnReq = false;
void anomRelearn() { relearnReq = true; }     // vanuit de webtaak; uitgevoerd in de hoofdlus

static void doRelearn() {
  relearnReq = false;
  st = AnomState();
  st.learnFrom = historyTimeValid() ? (uint32_t) time(nullptr) : 0;
  save();
  logf('I', "afwijking", "Opnieuw leren gestart (14 dagen)");
}

// 1× per minuut vanuit de hoofdlus
void anomMinute() {
  if (!cfg.anomOn || !historyTimeValid() || !loriaOnline) return;
  if (!st.learnFrom) { st.learnFrom = (uint32_t) time(nullptr); dirty = true; }
  bool learn = learning();
  // stabiel CV-bedrijf: compressor > 10 min, niet ontdooien, geen tapwater, geen bijverwarming
  float kan = rv("kanaal"), klep = rv("klepstand");
  bool cv = der.comp && !der.defrost && !der.sww && !der.heater && der.curRunSec > 600 &&
            (isnan(kan) || (int) kan == 0x20) && (isnan(klep) || (int) klep != 2);
  if (!cv) return;
  float q = rv("debiet"), ps = rv("pompstand");
  if (!isnan(q) && q > 1 && !isnan(ps) && ps >= 1 && ps <= 4) {
    int p = (int) ps;
    if (learn) { st.flowSum[p] += q; st.flowN[p]++; }
    else if (st.flowN[p] >= MIN_REF) {
      if (!st.flowCurN[p]) st.flowCur[p] = st.flowSum[p] / st.flowN[p];
      st.flowCur[p] += (q - st.flowCur[p]) * EW_FLOW;
      st.flowCurN[p]++;
    }
    dirty = true;
  }
  float kw = rv("warmte_cv_kw"), ld = rv("compressor_last");
  int b = band(rv("buiten_gem"));
  if (!isnan(kw) && !isnan(ld) && ld >= 20 && kw > 0.2f && b >= 0) {
    float e = kw / ld;
    if (learn) { st.effSum[b] += e; st.effN[b]++; }
    else if (st.effN[b] >= MIN_REF) {
      if (!st.effCurN[b]) st.effCur[b] = st.effSum[b] / st.effN[b];
      st.effCur[b] += (e - st.effCur[b]) * EW;
      st.effCurN[b]++;
    }
    dirty = true;
  }
}

void anomLoop() {
  if (relearnReq) doRelearn();
  uint32_t now = millis();
  if (now - lastMinAt >= 60000) { lastMinAt = now; anomMinute(); }
  if (dirty && now - lastSaveAt > 3600000UL) save();
}

// ---------------------------------------------------------------- oordeel
struct Verdict { int st; float ref, cur, pct; int detail; };   // st: 0 uit, 1 leren, 2 ok, 3 afwijking, 4 te weinig data

static Verdict flowVerdict() {
  Verdict v{4, NAN, NAN, NAN, -1};
  if (!cfg.anomOn) { v.st = 0; return v; }
  float ps = rv("pompstand");
  int p = (!isnan(ps) && ps >= 1 && ps <= 4) ? (int) ps : 4;
  v.detail = p;
  if (st.flowN[p]) v.ref = st.flowSum[p] / st.flowN[p];
  if (learning()) { v.st = 1; return v; }
  if (st.flowN[p] < MIN_REF || st.flowCurN[p] < MIN_CUR) return v;
  v.cur = st.flowCur[p];
  v.pct = (v.cur / v.ref - 1) * 100;
  v.st = v.cur < v.ref * LIMIT ? 3 : 2;
  return v;
}

static Verdict effVerdict() {
  Verdict v{4, NAN, NAN, NAN, -1};
  if (!cfg.anomOn) { v.st = 0; return v; }
  if (learning()) {
    v.st = 1;
    int b = band(rv("buiten_gem"));
    if (b >= 0 && st.effN[b]) { v.ref = st.effSum[b] / st.effN[b]; v.detail = b; }
    return v;
  }
  // de slechtste band met genoeg gegevens telt
  for (int b = 0; b < NB; b++) {
    if (st.effN[b] < MIN_REF || st.effCurN[b] < MIN_CUR) continue;
    float ref = st.effSum[b] / st.effN[b], pct = (st.effCur[b] / ref - 1) * 100;
    if (v.detail < 0 || pct < v.pct) { v.ref = ref; v.cur = st.effCur[b]; v.pct = pct; v.detail = b; }
  }
  if (v.detail >= 0) v.st = v.cur < v.ref * LIMIT ? 3 : 2;
  return v;
}

static Verdict defVerdict() {
  Verdict v{4, NAN, NAN, NAN, -1};
  if (!cfg.anomOn) { v.st = 0; return v; }
  float best = -1e9f;
  for (int b = 0; b < NB; b++) {                // de band die het verst boven de grens zit telt
    if (defRefN[b] < 5 || defCurN[b] < 3) continue;
    float over = defCur[b] - (defRef[b] * 1.5f + 2);
    if (over > best) { best = over; v.ref = defRef[b]; v.cur = defCur[b]; v.detail = b; }
  }
  if (v.detail >= 0) {
    v.pct = v.ref > 0 ? (v.cur / v.ref - 1) * 100 : NAN;
    v.st = v.cur > v.ref * 1.5f + 2 ? 3 : 2;
  }
  return v;
}

static void putV(JsonObject o, const Verdict &v, int dec) {
  static const char *S[] = {"uit", "leren", "ok", "afwijking", "weinig"};
  o["st"] = S[v.st];
  auto f = [&](const char *k, float x, int d) { if (isnan(x)) o[k] = nullptr; else o[k] = serialized(String(x, d)); };
  f("ref", v.ref, dec); f("cur", v.cur, dec); f("pct", v.pct, 0);
  if (v.detail >= 0) o["d"] = v.detail;
}

void anomJson(JsonObject o) {
  o["on"] = cfg.anomOn;
  o["from"] = st.learnFrom;
  o["learn_until"] = st.learnFrom ? st.learnFrom + LEARN_S : 0;
  putV(o["flow"].to<JsonObject>(), flowVerdict(), 1);
  putV(o["eff"].to<JsonObject>(), effVerdict(), 4);
  putV(o["defr"].to<JsonObject>(), defVerdict(), 1);
}

// melding (vanuit alertsUpdate): tekst van alle afwijkingen, leeg = geen
String anomAlertText() {
  if (!cfg.anomOn) return String("");
  String t;
  char b[120];
  Verdict f = flowVerdict(), e = effVerdict(), d = defVerdict();
  if (f.st == 3) { snprintf(b, sizeof b, "debiet %.1f L/min, normaal %.1f bij pompstand %d (vuilfilter of lucht?)", f.cur, f.ref, f.detail); t += b; }
  if (e.st == 3) {
    snprintf(b, sizeof b, "%srendement %.0f %% lager bij buiten %s (koudemiddel of verdamper?)", t.length() ? "; " : "",
             -e.pct, bandTxt(e.detail).c_str());
    t += b;
  }
  if (d.st == 3) {
    snprintf(b, sizeof b, "%sontdooien %.1f× per dag, normaal %.1f bij buiten %s (verdamper?)", t.length() ? "; " : "",
             d.cur, d.ref, bandTxt(d.detail).c_str());
    t += b;
  }
  return t;
}
