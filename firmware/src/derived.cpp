// Afgeleide waarden: delta T, thermisch vermogen, COP, compressorstarts, ontdooien en totaaltellers
// Draait in de hoofdlus (niet in de bus- of MQTT-taak)
#include "loribus.h"
#include "counter.h"
#include <Preferences.h>

Derived der;
static Preferences prefs;
static CounterGuard gCv, gSww, gEl;   // Loria-dagtellers warmte en (optioneel) kWh-meter via MQTT
static bool lastComp = false;
static uint32_t runStartMs = 0;
static uint32_t lastSaveAt = 0, defrostSince = 0, negSince = 0, lastRoundAt = 0;
static bool dirty = false;
static std::atomic<uint32_t> pendingElecBits{0}, pendingEnergyBits{0};
static std::atomic<bool> pendingElec{false}, pendingEnergy{false};
static constexpr uint32_t EL_FRESH_MS = 120000;          // vermogen ouder dan 2 min = onbekend
static float startsBase = NAN;        // stand van de Loria-startteller bij het begin van de dag
static constexpr uint32_t ENERGY_FRESH_MS = 30UL * 60 * 1000;   // kWh-meter ouder dan 30 min = niet meer gebruiken

void derivedLoad() {
  prefs.begin("loribus", false);
  der.totCv = prefs.getDouble("totCv", 0);
  der.totSww = prefs.getDouble("totSww", 0);
  der.totEl = prefs.getDouble("totEl", 0);
  gCv.last = prefs.getFloat("lastCv", NAN);
  gSww.last = prefs.getFloat("lastSww", NAN);
  gEl.last = prefs.getFloat("lastE", NAN);
  der.startsToday = prefs.getUShort("starts", 0);
  der.defrostsToday = prefs.getUChar("defr", 0);
  der.defrostSecToday = prefs.getUShort("defrS", 0);
  der.runsToday = prefs.getUShort("runs", 0);
  der.runSecToday = prefs.getULong("runS", 0);
  der.runMinSec = prefs.getULong("runMin", 0);
  der.runMaxSec = prefs.getULong("runMax", 0);
  der.loadSum = prefs.getDouble("ldSum", 0);
  der.loadT = prefs.getDouble("ldT", 0);
  startsBase = prefs.getFloat("stBase", NAN);
  // kWh-meter: grote waarden, alleen een vervangen meter (omlaag) of nieuw beginpunt; reset telt niet mee
  gEl.maxAbs = 1e7f;
  gEl.resetAdds = false;
  gEl.maxKw = 15.0f;
  logf('I', "energie", "Totaal warmte CV %.1f kWh, tapwater %.1f kWh, elektrisch %.1f kWh", der.totCv, der.totSww, der.totEl);
}

void derivedSave() {
  prefs.putDouble("totCv", der.totCv);
  prefs.putDouble("totSww", der.totSww);
  prefs.putDouble("totEl", der.totEl);
  prefs.putFloat("lastCv", gCv.last);
  prefs.putFloat("lastSww", gSww.last);
  prefs.putFloat("lastE", gEl.last);
  prefs.putUShort("starts", der.startsToday);
  prefs.putUChar("defr", der.defrostsToday);
  prefs.putUShort("defrS", der.defrostSecToday);
  prefs.putFloat("stBase", startsBase);
  prefs.putUShort("runs", der.runsToday);
  prefs.putULong("runS", der.runSecToday);
  prefs.putULong("runMin", der.runMinSec);
  prefs.putULong("runMax", der.runMaxSec);
  prefs.putDouble("ldSum", der.loadSum);
  prefs.putDouble("ldT", der.loadT);
  dirty = false;
  lastSaveAt = millis();
}

void derivedNewDay() {
  der.startsToday = 0;
  startsBase = rv("compressorstarts");      // nieuwe dag: huidige stand van de teller van de Loria
  der.defrostsToday = 0;
  der.defrostSecToday = 0;
  der.runsToday = 0; der.runSecToday = 0; der.runMinSec = der.runMaxSec = 0;
  der.loadSum = der.loadT = 0; der.loadAvgToday = NAN;
  derivedSave();
}

// 1.18.20: de Loria zet haar dagtellers om middernacht op 0. Een daling naar bijna 0 tussen 23:55 en 00:15 is dus normaal
// en komt niet meer als waarschuwing in het logboek (het meetellen gebeurt zoals altijd).
static bool midnightDrop(float before, float v) {
  if (!historyTimeValid() || !(v < 1.0f) || !(before > v)) return false;
  time_t t = time(nullptr);
  struct tm tm; localtime_r(&t, &tm);
  int mn = tm.tm_hour * 60 + tm.tm_min;
  return mn < 15 || mn >= 23 * 60 + 55;
}

// Tellerstand verwerken met sprongcontrole; meldt bijzonderheden in het logboek
static void accumulate(CounterGuard &g, float v, double &tot, const char *naam) {
  if (isnan(v)) return;
  float before = g.last;
  CounterGuard::Ev ev;
  double add = g.step(v, millis(), ev);
  if (add > 0) { tot += add; dirty = true; }
  if (g.last != before) dirty = true;
  switch (ev) {
    case CounterGuard::REJECT:
      if (g.candN == 1 && !midnightDrop(before, v)) logf('W', "energie", "%s: sprong %.1f -> %.1f kWh genegeerd (onmogelijk snel)", naam, before, v);
      break;
    case CounterGuard::RESET:
      if (!midnightDrop(before, v)) logf('I', "energie", "%s: teller teruggezet (%.1f -> %.1f kWh), %.2f kWh meegeteld", naam, before, v, add);
      break;
    case CounterGuard::REBASE:
      logf('W', "energie", "%s: nieuw beginpunt %.1f kWh na sprong van %.1f kWh (niets meegeteld)", naam, v, v - before);
      break;
    default: break;
  }
}

static const char *faseTekst(int f) {
  switch (f) {
    case 1: return "Rust";
    case 2: return "CV voorbereiden";
    case 3: return "Verwarmen";
    case 6: return "Tapwater voorbereiden";
    case 7: return "Tapwater verwarmen";
    default: return "Onbekend";
  }
}

static void putBits(std::atomic<uint32_t> &bits, std::atomic<bool> &flag, float v) {
  uint32_t b;
  memcpy(&b, &v, 4);
  bits = b;
  flag = true;
}
static float getBits(std::atomic<uint32_t> &bits) {
  uint32_t b = bits;
  float v;
  memcpy(&v, &b, 4);
  return v;
}

void derivedSetElectric(float watt) { putBits(pendingElecBits, pendingElec, watt); }     // MQTT-taak: alleen doorgeven
void derivedSetEnergy(float kwh) { putBits(pendingEnergyBits, pendingEnergy, kwh); }

void derivedApplyPending() {
  uint32_t now = millis();
  bool haveP = pendingElec.exchange(false), haveE = pendingEnergy.exchange(false);
  if (!cfg.copEnabled) return;
  bool energyFresh = der.eAt && now - der.eAt < ENERGY_FRESH_MS;
  if (haveE) {
    float kwh = getBits(pendingEnergyBits);
    if (!isnan(kwh) && kwh >= 0) {
      accumulate(gEl, kwh, der.totEl, "kWh-meter");
      der.eAt = now;
      energyFresh = true;
    }
  }
  if (haveP) {
    float watt = getBits(pendingElecBits);
    if (isnan(watt) || watt < 0 || watt > 20000) return;
    // zonder kWh-meter: verbruik bijhouden door het vermogen over de tijd op te tellen
    if (!energyFresh && der.pElAt && now - der.pElAt < EL_FRESH_MS && !isnan(der.pEl))
      der.totEl += der.pEl * (now - der.pElAt) / 3.6e9;   // W x ms -> kWh
    der.pEl = watt;
    der.pElAt = now;
    dirty = true;
  }
}

void derivedUpdate() {
  uint32_t now = millis();
  uint32_t dtRound = lastRoundAt ? now - lastRoundAt : 0;
  lastRoundAt = now;
  float sup = rv("aanvoer"), ret = rv("retour"), q = rv("debiet");
  der.dT = (isnan(sup) || isnan(ret)) ? NAN : sup - ret;
  // warmtevermogen (1.18): bij voorkeur de eigen meting van de Loria (C67229 + C6728C = FCD0 + FCD4, × 36 W; de integraal
  // klopt met de dagtellers). Debiet × ΔT blijft als reserve en ter vergelijking (pThFlow).
  der.pThFlow = (isnan(q) || isnan(der.dT)) ? NAN : (q < 1.0f ? 0.0f : q / 60.0f * 4.186f * der.dT);
  float lcv = rv("warmte_cv_kw"), lsw = rv("warmte_sww_kw");
  if (!isnan(lcv) || !isnan(lsw)) { der.pTh = (isnan(lcv) ? 0.0f : lcv) + (isnan(lsw) ? 0.0f : lsw); der.pThSrc = 1; }
  else { der.pTh = der.pThFlow; der.pThSrc = isnan(der.pThFlow) ? 0 : 2; }
  if (!cfg.copEnabled || (der.pElAt && now - der.pElAt > EL_FRESH_MS)) der.pEl = NAN;   // uit of geen verse meting
  if (!cfg.copEnabled) { der.pElAt = 0; der.eAt = 0; }
  der.elSrc = !cfg.copEnabled ? 0 : (der.eAt && now - der.eAt < ENERGY_FRESH_MS) ? 2 : !isnan(der.pEl) ? 1 : 0;
  der.cop = (!isnan(der.pEl) && !isnan(der.pTh) && der.pEl >= 150 && der.pTh > 0) ? der.pTh * 1000.0f / der.pEl : NAN;

  float stap = rv("compressor_stap"), fase = rv("fase");
  bool comp = !isnan(stap) && (int) stap == 3;          // hoge byte van C4 30 FD: 1 = uit, 3 = aan
  if (comp && !lastComp) { der.startsToday++; dirty = true; runStartMs = now; }
  if (!comp && lastComp && !runStartMs) der.lastRunSec = 0;   // begin niet gezien (herstart tijdens de run): onbekend
  if (!comp && lastComp && runStartMs) {        // draaiperiode afgerond
    uint32_t sec = (now - runStartMs) / 1000;
    der.lastRunSec = sec; der.runsToday++; der.runSecToday += sec;
    if (!der.runMinSec || sec < der.runMinSec) der.runMinSec = sec;
    if (sec > der.runMaxSec) der.runMaxSec = sec;
    runStartMs = 0; dirty = true;
    logf('I', "loria", "Compressor gestopt na %lu min", (unsigned long) (sec / 60));
  }
  der.curRunSec = comp && runStartMs ? (now - runStartMs) / 1000 : 0;
  lastComp = comp;
  {
    float ld = rv("compressor_last");
    if (comp && !isnan(ld) && dtRound && dtRound < 120000) { der.loadSum += ld * dtRound / 1000.0; der.loadT += dtRound / 1000.0; }
    der.loadAvgToday = der.loadT > 60 ? (float) (der.loadSum / der.loadT) : NAN;
  }
  // Starts vandaag uit de eigen teller van de Loria (C6 03 9B; tapwaterstarts tellen mee, ontdooien niet)
  float cnt = rv("compressorstarts");
  if (!isnan(cnt)) {
    if (isnan(startsBase) || cnt + 0.5f < startsBase) { startsBase = cnt - der.startsToday; dirty = true; }   // eerste keer of teller gereset
    uint16_t st = (uint16_t) max(0.0f, cnt - startsBase);
    if (st != der.startsToday) { der.startsToday = st; dirty = true; }
    der.startsFromLoria = true;
  } else der.startsFromLoria = false;
  // bijverwarming, boost en noodbedrijf
  float hv = rv("bijverwarming"), hh = rv("bijverw_hele"), hf = rv("bijverw_frac");
  der.heater = !isnan(hv) && hv > 0;
  der.heaterKwhToday = (isnan(hh) || isnan(hf)) ? NAN : (hh + hf / 100.0f) * 0.1f;
  float ew = rv("element_tapwater");
  der.dhwEl = !isnan(ew) && ew > 0;
  float bo = rv("boost"), em = rv("noodbedrijf");
  der.boost = !isnan(bo) && bo > 0;
  der.emergency = !isnan(em) && em > 0;
  der.comp = comp;
  der.sww = !isnan(fase) && ((int) fase == 6 || (int) fase == 7);
  der.fase = isnan(fase) ? "Onbekend" : faseTekst((int) fase);

  // Ontdooien. Voorkeur (1.14, volglijst 29 nov: 7 van 7 ontdooiingen): de compressor blijft aan, maar de vraag van het
  // verwarmingskanaal (FCD0) zakt naar ≤ 20 en er is geen tapwater (F68D ≠ 0x50, FCD4 = 0, fase ≠ 6/7); start na 3 minuten, einde zodra
  // de vraag weer boven 20 komt of de compressor stopt.
  // Zonder FCD0: koudemiddelvoeler (C4 74 8A) < 15 °C en aanvoer kouder dan retour; start na 60 s.
  float km = rv("koudemiddel"), vr = rv("vraag_cv"), kn = rv("kanaal"), vs = rv("vraag_sww"), ld = rv("compressor_last");
  bool useFcd = !isnan(vr) && !isnan(ld);
  der.defrostSrc = useFcd ? 1 : 0;
  bool cand, endNow;
  uint32_t needMs;
  if (useFcd) {
    cand = comp && ld > 0 && vr <= 20 && !der.sww && (isnan(kn) || (int) kn != 0x50) && (isnan(vs) || vs <= 0);
    endNow = !comp || vr > 20 || der.sww;
    needMs = 180000;
  } else {
    bool cold = isnan(km) || km < 15.0f;
    cand = cold && !isnan(der.dT) && der.dT < -0.3f && !isnan(q) && q > 3.0f;
    endNow = isnan(der.dT) || der.dT > 0.0f || (!isnan(km) && km > 15.0f);
    needMs = 60000;
  }
  if (cand) { if (!negSince) negSince = now ? now : 1; }
  else negSince = 0;
  if (!der.defrost && negSince && now - negSince >= needMs) {
    der.defrost = true;
    defrostSince = negSince;
    if (der.defrostsToday < 255) der.defrostsToday++;
    if (der.defrostSecToday < 65535 - needMs / 1000) der.defrostSecToday += needMs / 1000;   // de wachttijd hoort er al bij
    logf('I', "loria", "Ontdooien gestart (%u vandaag, %s)", der.defrostsToday, useFcd ? "vraag CV = 0" : "koudemiddel/ΔT");
    dirty = true;
  } else if (der.defrost && endNow) {
    der.defrost = false;
    der.lastDefrostSec = (now - defrostSince) / 1000;
    logf('I', "loria", "Ontdooien klaar na %lu s", (unsigned long) der.lastDefrostSec);
  }

  // Geschatte COP (1.18): factor × Carnot. Condensatie = aanvoer + 3 K, verdamping = luchtvoeler buitenunit − 6 K
  // (zonder buitenunit: buitentemperatuur). Alleen als de compressor draait en niet tijdens ontdooien. Een schatting,
  // geen meting: de gemeten COP (stroom via MQTT) blijft apart bestaan.
  {
    float odu = rv("buitenunit");
    if (isnan(odu)) odu = rv("buiten");
    float tc = sup + 3.0f + 273.15f, te = odu - 6.0f + 273.15f, lift = tc - te;
    der.copEst = (comp && !der.defrost && !isnan(sup) && !isnan(odu) && lift >= 10.0f)
                   ? constrain(cfg.copEstFactor * tc / lift, 1.0f, 7.0f) : NAN;
  }
  if (der.defrost && dtRound && dtRound < 120000) der.defrostSecToday = min<uint32_t>(65535, der.defrostSecToday + dtRound / 1000);

  // Loria-dagtellers (kWh, per dag): alleen geloofwaardige stappen meetellen
  accumulate(gCv, rv("warmte_cv_dag"), der.totCv, "Warmte CV");
  accumulate(gSww, rv("warmte_sww_dag"), der.totSww, "Warmte tapwater");

  if (dirty && now - lastSaveAt > 10UL * 60 * 1000) derivedSave();
}
