// Pauzes in de verwarming via de par. 36-timer van de Loria (RAM 87 F1E8, seconden) – 1.15
//
// Bevestigd op 4–5 dec 2026:
//  - F1E8 schrijven (werkgeheugen, geen EEPROM-slijtage) start, verlengt, verkort of stopt (0) een geforceerde verwarmingsstop.
//  - Werkt alleen als par. 36 (87 8292, lage byte, ×0,1 °C/h) > 0. Bij 0 zet de regelaar F1E8 direct terug op 0.
//  - Blokkeert alleen CV: tapwater start en loopt gewoon door, de timer telt door.
//  - De pomp loopt na een stop ~3 min na en staat daarna stil tot de pauze voorbij is.
//  - Na het einde start de compressor ~1 min later (F1A2/F1A4 bepalen het vroegste moment).
//  - De regelaar bewaakt bij F1E8 geen minimale looptijd: een pauze bij draaiende compressor stopt hem direct
//    (kost een extra start). De automaat doet dat daarom nooit: hij verlengt alleen de uit-tijd na een stop
//    die de Loria zelf maakt.
//
// Automaat (elk onderdeel apart aan te zetten):
//  - Pendelrem: was de run korter dan pz_min_run, dan na de stop uit tot pz_off minuten.
//  - Dure uren (invoer/prijzen): na elke CV-stop in een duur uur uit tot pz_price_off minuten.
//  - Zonnestroom (invoer/net_vermogen): bij teruglevering geen pauze, en een eigen pauze wordt afgebroken.
// Veiligheid: niet onder pz_tmin buiten, niet als de koudste kamer onder de ondergrens zit (invoer/kamertemp_min),
// hooguit pz_max minuten per keer en pz_day_max minuten per dag, niet na tapwater of ontdooien, niet bij storing.
#include "loribus.h"
#include <time.h>
#include <stdarg.h>
#include <Preferences.h>
#include "pzlearn.h"

PzInfo pzInfo;

static bool lastComp = false, handled = true, stopOwn = false;
static uint32_t stopAtMs = 0, lastDhwMs = 0, lastDefrostMs = 0;
static uint32_t writeMs = 0, verifyAt = 0;
static uint32_t wantSec = 0;              // laatst geschreven waarde
static uint8_t failStreak = 0;
static bool ownIsPrice = false;
static uint32_t dayYmd = 0;
static char lastBuf[96] = "";
// lerende pendelrem (1.16): tabel per band buitentemperatuur; staat in het werkgeheugen van de ESP en gaat
// hooguit één keer per dag (en voor een herstart) naar de eigen flash (NVS). Niets naar de Loria-EEPROM.
static pzl::Band bands[pzl::NB];
static bool bandsLoaded = false, bandsDirty = false;
static uint32_t learnSeq = 1;
static int8_t armBand = -1;           // band van de lopende/net afgelopen pendelrem-pauze
static uint8_t armState = 0;          // 0 niets, 1 pauze loopt, 2 run na de pauze loopt (wordt gemeten)
static uint32_t armBefore = 0;        // de korte run die tot de pauze leidde (s)
static uint16_t startPauseS() { return (uint16_t) cfg.pzOff * 60; }

static void bandsLoad() {
  bandsLoaded = true;
  Preferences p;
  if (!p.begin("pzlearn", true)) return;
  if (p.getBytesLength("b") == sizeof bands) p.getBytes("b", bands, sizeof bands);
  p.end();
}
void pzSave() {
  if (!bandsDirty) return;
  Preferences p;
  if (!p.begin("pzlearn", false)) return;
  p.putBytes("b", bands, sizeof bands);
  p.end();
  bandsDirty = false;
}
void pzLearnReset() {
  for (auto &b : bands) b = pzl::Band();
  bandsDirty = true;
  pzSave();
  learnSeq++;
  armState = 0;
  alertSet(AL_PZ_NOEFFECT, false, "");
  logf('I', "pauze", "Geleerde pauzes gewist; alle banden beginnen weer op %u min", cfg.pzOff);
}
uint32_t pzLearnSeq() { return learnSeq; }

static uint32_t ymdNow() {
  time_t t = time(nullptr);
  if (t < 1700000000) return 0;
  struct tm tm;
  localtime_r(&t, &tm);
  return (tm.tm_year + 1900) * 10000 + (tm.tm_mon + 1) * 100 + tm.tm_mday;
}

static void setLast(const char *fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(lastBuf, sizeof lastBuf, fmt, ap);
  va_end(ap);
  pzInfo.last = lastBuf;
}

static bool dhwNow() {
  float kan = rv("kanaal"), vs = rv("vraag_sww");
  return der.sww || (!isnan(kan) && (int) kan == 0x50) || (!isnan(vs) && vs > 0);
}

static int8_t priceClassNow() {
  if (!bsInfo.timeOk || !bsInfo.hour0) return 0;
  time_t t = time(nullptr);
  int idx = (int) (((uint32_t) t - bsInfo.hour0) / 3600);
  return (idx >= 0 && idx < 24) ? bsInfo.pzCls[idx] : 0;
}

static bool exporting() {
  float w = bsInfo.netW;                  // NAN = geen verse waarde (2 min)
  return !isnan(w) && w <= -(float) cfg.pzSunW;
}

bool pzStart(uint32_t sec, const char *why, bool manual, String &err) {
  if (!loriaOnline) { err = "Geen verbinding met de Loria."; return false; }
  if (sec > 0) {
    float p36 = rv("par36");
    if (isnan(p36)) { err = "Par. 36 is nog niet gelezen; probeer het over een minuut opnieuw."; return false; }
    if (p36 <= 0) { err = "Par. 36 staat op 0: dan negeert de Loria de pauzetimer. Zet par. 36 op 1–4 (display, of expert 87 8292)."; return false; }
    if (der.defrost) { err = "Niet tijdens ontdooien."; return false; }
    float tOut = rv("buiten");
    if (!isnan(tOut) && tOut < cfg.pzTMin) { snprintf(lastBuf, sizeof lastBuf, "Buiten %.1f °C is kouder dan de grens %.1f °C.", tOut, cfg.pzTMin); err = lastBuf; return false; }
    uint32_t cap = manual ? 240UL * 60 : (uint32_t) cfg.pzMax * 60;
    if (sec > cap) sec = cap;
  }
  if (!loriaWrite87(0xF1E8, (uint16_t) sec, nullptr, err, false, true)) return false;
  writeMs = millis() ? millis() : 1;
  wantSec = sec;
  verifyAt = sec ? writeMs + 25000 : 0;
  loriaPollNow("pauze_par36");
  armState = 0;                        // elke nieuwe schrijfactie: lopende meting telt niet (wordt na een pendelrem-pauze opnieuw gezet)
  if (sec) {
    pzInfo.own = true;
    pzInfo.why = why;
    ownIsPrice = !strcmp(why, "dure uren");
    pzInfo.countToday++;
    if (!manual) pzInfo.secToday += sec;
    logf('I', "pauze", "Pauze verwarming %lu min (%s)", (unsigned long) ((sec + 30) / 60), why);
  } else {
    if (pzInfo.own) logf('I', "pauze", "Pauze gestopt (%s)", why);
    pzInfo.own = false;
    pzInfo.why = "";
  }
  return true;
}

void pzStep() {
  uint32_t now = millis();
  if (!bandsLoaded) bandsLoad();
  uint32_t ymd = ymdNow();
  if (ymd && ymd != dayYmd) { if (dayYmd) pzSave(); dayYmd = ymd; pzInfo.countToday = 0; pzInfo.secToday = 0; }

  float rem = rv("pauze_par36");
  pzInfo.remain = isnan(rem) ? 0 : (uint16_t) rem;
  pzInfo.active = !isnan(rem) && rem > 0;
  pzInfo.par36 = rv("par36");
  pzInfo.priceCls = priceClassNow();
  pzInfo.netW = bsInfo.netW;
  if (pzInfo.own && !pzInfo.active && (!verifyAt || now > verifyAt) && now - writeMs > 30000) { pzInfo.own = false; pzInfo.why = ""; }

  // controle: is de geschreven waarde overgenomen?
  if (verifyAt && (int32_t) (now - verifyAt) >= 0) {
    verifyAt = 0;
    uint32_t el = (now - writeMs) / 1000;
    if (wantSec > el + 20 && (isnan(rem) || rem < 1)) {
      failStreak++;
      pzInfo.own = false;
      armState = 0;
      logf('W', "pauze", "Pauze niet overgenomen (F1E8 = 0); par. 36 = %.1f", pzInfo.par36);
      if (failStreak >= 3 && !pzInfo.fault) {
        pzInfo.fault = true;
        alertRaise(AL_PAUSE, "de Loria neemt de pauzetimer niet over (3 keer); automatische pauzes staan uit. Controleer par. 36.");
      }
    } else failStreak = 0;
  }

  bool comp = der.comp, dhw = dhwNow();
  if (dhw) lastDhwMs = now ? now : 1;
  if (der.defrost) lastDefrostMs = now ? now : 1;
  if (armState && (dhw || der.defrost)) armState = 0;            // tapwater of ontdooien: deze meting telt niet
  if (comp && !lastComp && armState == 1) armState = pzInfo.active ? 0 : 2;   // eerste run na de pauze
  if (!comp && lastComp) { stopAtMs = now ? now : 1; handled = false; stopOwn = pzInfo.own && pzInfo.active; }
  if (comp) handled = true;
  lastComp = comp;

  bool autoOn = (cfg.pzAuto || cfg.pzPrice) && !pzInfo.fault;
  float tOut = rv("buiten");
  bool cold = !isnan(tOut) && tOut < cfg.pzTMin;
  bool roomCold = !isnan(bsInfo.roomMin) && bsInfo.roomMin < cfg.pzRoomMin;
  bool sun = cfg.pzSun && exporting();
  int curBand = pzl::bandOf(tOut);
  pzInfo.band = curBand;
  String err;

  // eigen pauze afbreken als de omstandigheden veranderen
  if (pzInfo.own && pzInfo.active && loriaOnline) {
    const char *why = sun ? "zonnestroom" : cold ? "te koud buiten" : roomCold ? "kamer te koud" : (ownIsPrice && pzInfo.priceCls != 1 && !strcmp(pzInfo.why, "dure uren")) ? "duur uur voorbij" : nullptr;
    if (why && strcmp(pzInfo.why, "handmatig") != 0) { if (pzStart(0, why, false, err)) setLast("Pauze afgebroken: %s", why); }
  }

  // na een stop van de Loria zelf
  if (!handled && !comp && loriaOnline) {
    handled = true;
    uint32_t run = der.lastRunSec;     // 0 = onbekend (bijv. Loribus herstart tijdens de run)
    uint32_t target = (uint32_t) cfg.pzMinRun * 60;
    bool afterDhw = lastDhwMs && now - lastDhwMs < 120000, nearDefrost = lastDefrostMs && now - lastDefrostMs < 600000;

    // 1. leren van de run na een pendelrem-pauze (alleen in de stand "lerend")
    if (armState == 2 && armBand >= 0 && cfg.pzMode == 1 && run > 0 && !stopOwn && !afterDhw && !nearDefrost) {
      pzl::Band &bd = bands[armBand];
      uint8_t wasOff = bd.off;
      uint16_t before = pzl::pauseOf(bd, startPauseS());
      int8_t adj = pzl::learn(bd, startPauseS(), run, armBefore, target, (uint32_t) cfg.pzMax * 60, (uint32_t) time(nullptr));
      bandsDirty = true; learnSeq++;
      logf('I', "pauze", "Leren band %+.0f…%+.0f °C: run na pauze %lu min (doel %u) → pauze %u → %u min%s",
           pzl::bandLo(armBand), pzl::bandLo(armBand) + pzl::BW, (unsigned long) (run / 60), cfg.pzMinRun,
           (unsigned) ((before + 30) / 60), (unsigned) ((bd.pauseS + 30) / 60), adj > 0 ? " (langer)" : adj < 0 ? " (korter)" : "");
      if (bd.off && !wasOff) {
        char t[120];
        snprintf(t, sizeof t, "band %.0f…%.0f °C: 5 keer geen langere run na de pauze; pendelrem staat daar uit (bypass, zones?)", pzl::bandLo(armBand), pzl::bandLo(armBand) + pzl::BW);
        alertSet(AL_PZ_NOEFFECT, true, t);
      }
    }
    armState = 0;

    // 2. uit-tijd verlengen?
    if (!autoOn) { pzInfo.last = ""; }
    else if (stopOwn) setLast("Stop door eigen pauze");
    else if (afterDhw) setLast("Stop na tapwater: geen pauze");
    else if (nearDefrost) setLast("Stop rond ontdooien: geen pauze");
    else if (sun) setLast("Teruglevering: geen pauze");
    else if (cold) setLast("Buiten %.1f °C: geen pauze", tOut);
    else if (roomCold) setLast("Kamer %.1f °C onder %.1f °C: geen pauze", bsInfo.roomMin, cfg.pzRoomMin);
    else if (isnan(pzInfo.par36) || pzInfo.par36 <= 0) setLast("Par. 36 staat op 0: pauze niet mogelijk");
    else {
      uint32_t off = 0;
      const char *why = "";
      bool bandOff = false;
      if (cfg.pzAuto && run > 0 && run < target) {
        if (cfg.pzMode == 1) {
          if (curBand < 0) off = startPauseS();
          else if (bands[curBand].off) bandOff = true;
          else off = pzl::pauseFor(bands[curBand], startPauseS(), run, target);
        } else off = startPauseS();
        if (off) why = "pendelrem";
      }
      if (cfg.pzPrice && pzInfo.priceCls == 1 && (uint32_t) cfg.pzPriceOff * 60 > off) { off = (uint32_t) cfg.pzPriceOff * 60; why = "dure uren"; }
      if (off > (uint32_t) cfg.pzMax * 60) off = (uint32_t) cfg.pzMax * 60;
      uint32_t el = (now - stopAtMs) / 1000;
      uint32_t left = (uint32_t) cfg.pzDayMax * 60 > pzInfo.secToday ? (uint32_t) cfg.pzDayMax * 60 - pzInfo.secToday : 0;
      uint32_t w = off > el ? off - el : 0;
      if (w > left) w = left;
      if (!off) setLast(bandOff ? "Run %lu min: pendelrem staat uit in deze band (hielp niet)" : run ? "Run %lu min: geen pauze nodig" : "Runtijd onbekend: geen pauze", (unsigned long) (run / 60));
      else if (!left) setLast("Dagmaximum pauzes bereikt");
      else if (w < 240) setLast("Run %lu min: verlenging te kort, geen pauze", (unsigned long) (run / 60));
      else if (pzStart(w, why, false, err)) {
        setLast("Run %lu min: uit tot %lu min (%s%s)", (unsigned long) (run / 60), (unsigned long) ((w + el + 30) / 60), why,
                !strcmp(why, "pendelrem") ? (cfg.pzMode == 1 ? ", lerend" : ", vast") : "");
        if (!strcmp(why, "pendelrem") && cfg.pzMode == 1 && curBand >= 0) { armState = 1; armBand = (int8_t) curBand; armBefore = run; }
      } else setLast("Pauze niet gestart: %s", err.c_str());
    }
  }
}

void pzLearnJson(JsonArray a) {
  for (int i = 0; i < pzl::NB; i++) {
    const pzl::Band &b = bands[i];
    if (!b.n && !b.pauseS && !b.off && i != pzInfo.band) continue;
    JsonObject o = a.add<JsonObject>();
    o["lo"] = pzl::bandLo(i);
    o["hi"] = pzl::bandLo(i) + pzl::BW;
    o["pause_min"] = roundf(pzl::pauseOf(b, startPauseS()) / 6.0f) / 10.0f;
    if (b.n) o["run_avg_min"] = roundf(b.runAvgS / 6.0f) / 10.0f; else o["run_avg_min"] = nullptr;
    o["n"] = b.n;
    o["fail"] = b.fail;
    o["off"] = b.off != 0;
    o["adj"] = b.lastAdj;
    o["at"] = b.lastAt;
    o["now"] = i == pzInfo.band;
  }
}

void pzJson(JsonObject o) {
  o["active"] = pzInfo.active;
  o["own"] = pzInfo.own;
  o["remain_s"] = pzInfo.remain;
  o["why"] = pzInfo.why;
  o["last"] = pzInfo.last;
  o["fault"] = pzInfo.fault;
  o["count_today"] = pzInfo.countToday;
  o["auto_min_today"] = pzInfo.secToday / 60;
  if (!isnan(pzInfo.par36)) o["par36"] = pzInfo.par36;
  o["price_cls"] = pzInfo.priceCls;
  o["auto"] = cfg.pzAuto; o["price"] = cfg.pzPrice; o["sun"] = cfg.pzSun;
  o["mode"] = cfg.pzMode == 1 ? "lerend" : "vast";
  o["target_min"] = cfg.pzMinRun;
  o["measuring"] = armState == 2;
  if (cfg.pzMode == 1) pzLearnJson(o["learn"].to<JsonArray>());
}
