// Bediening: bedrijfsstanden, setpoints en weekprogramma's.
//
// Schrijven (alle adressen getest 23–28 nov 2026, binnen 87 8131–8300):
//   modus_cv        8241 lage byte   0 uit · 2 eco · 3 comfort · 4 PROG   (1 = afwezig: niet via Loribus)
//   modus_tapwater  8243 lage byte   idem
//   kamer           8247 woord       °C × 10 (comfort)
//   kamer_eco       824B woord       °C × 10 (eco; bevestigd 29 nov 2026)
//   sww_comfort     8179 hoge byte   °C
//   sww_eco         8263 hoge byte   °C
// Werkwijze per schrijfactie (één tegelijk, in de hoofdlus): woord lezen → alleen de eigen byte veranderen →
// gelijk? dan niet schrijven → 42 87 … (schrijfbewaking: dagteller + rem) → na 0,5 s teruglezen → OK / AFWIJKING.
//
// Weekprogramma's (werkgeheugen is leidend; test 15, 29 nov 2026):
//   verwarming circuit 1 F94B–F974 (kopie F9CC–F9F5), tapwater F9A1–F9CA; per dag 6 bytes (start/eind × 3) in kwartieren,
//   0x60 = 24:00, 0x64 = fase niet gebruikt. Plek 1 = ZONDAG, plek 2 = maandag … plek 7 = zaterdag.
//   EEPROM (wat het display toont): verwarming 8300–8329, tapwater 83A8–83D1. Na een stroomuitval komt het werkgeheugen
//   vermoedelijk weer uit het EEPROM; bij opslaan op het display overschrijft de regelaar het werkgeheugen.
//   Loribus schrijft alleen het werkgeheugen (42 87, geen EEPROM-slijtage) en leest elk woord terug.
//
// "Nu opwarmen": tapwaterstand op comfort (3) tot de lading klaar is, daarna terug naar de vorige stand.
#include "loribus.h"
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <time.h>

// byteSel: 0 lage byte, 1 hoge byte, 2 hoge nibble van de lage byte, 3 één bit (mask) aan/uit, 4 lage byte 00/FF, −1 woord.
// Alle varianten behalve −1 lezen eerst het hele woord en laten de overige bits en bytes ongemoeid.
struct WDef { const char *key; uint16_t addr; int8_t byteSel; float scale; float lo, hi; const char *reg; uint16_t mask; };
static const WDef WDEFS[] = {
  {"modus_cv",       0x8241,  0, 1,  0,  4, "modus_cv"},
  {"modus_tapwater", 0x8243,  0, 1,  0,  4, "modus_tapwater"},
  {"kamer",          0x8247, -1, 10, 16, 24, "kamer_comfort"},
  {"kamer_eco",      0x824B, -1, 10, 16, 24, "kamer_eco"},
  {"sww_comfort",    0x8179,  1, 1, 45, 60, "sww_comfort"},
  {"sww_eco",        0x8263,  1, 1, 35, 50, "sww_eco"},
  // pompstand (par. 70) alleen via REST; verschuiving (par. 31) sinds 1.18.1 ook in Installateursinstellingen
  {"stooklijn_verschuiving", 0x825B, 1, 10, -5, 5, "stooklijn_verschuiving"},   // hoge byte met teken ×10; lage byte = par. 30 blijft
  {"pompstand",      0x81B7,  2, 1,  1,  4, "pompstand"},      // byteSel 2 = hoge nibble van de lage byte
  // installateursinstellingen (1.18, sinds 1.18.7 onder Instellingen → Installateursinstellingen; ook REST en MQTT set/<key>)
  {"stooklijn_helling", 0x825B, 0, 10, 0.2f, 1.5f, "stooklijn_helling"},   // par. 30, lage byte ×10; hoge byte = par. 31 blijft
  {"max_aanvoer",    0x81AF,  0, 1, 30, 45, "max_aanvoer"},     // par. 32 (1.18.1): nooit boven 45 °C; hoge byte (0x14) blijft
  {"par7",           0x8223,  3, 1,  0,  1, "par7",  0x0004},   // verbod el. element CV; bit 0, bit 1 (par. 8) en hoge byte blijven
  {"par8",           0x8223,  3, 1,  0,  1, "par8",  0x0002},   // verbod el. element tapwater
  {"par71",          0x81E7,  0, 1,  0,  1, "par71"},           // automatische omschakeling stand-by; hoge byte = par. 72 blijft
  {"par73",          0x8185,  4, 1,  0,  1, "par73"},           // antilegionella: 00 uit / FF aan
  // par. 79 (compressorverbod bij ontlasting, 8163 bit 1) zat in 1.18.0–1.18.1; in 1.18.2 weer weggehaald (alleen nog lezen)
};

// ------------------------------------------------------------------ weekprogramma's
// blokken: 0 = verwarming (RAM F94A–F975), 1 = tapwater (RAM F9A0–F9CB), 2 = kopie verwarming (RAM F9CC–F9F5),
//          3 = verwarming EEPROM (8300–8329), 4 = tapwater EEPROM (83A8–83D1)
enum : uint8_t { PB_CV, PB_SWW, PB_CVCOPY, PB_CVEEP, PB_SWWEEP, PB_N };
static const uint16_t PBASE[PB_N] = {0xF94A, 0xF9A0, 0xF9CC, 0x8300, 0x83A8};
static const uint8_t PWORDS[PB_N] = {22, 22, 21, 21, 21};
static const uint8_t POFS[PB_N] = {1, 1, 0, 0, 0};    // programmabyte 0 = raw[POFS]
static uint8_t raw[PB_N][44];
static bool rawOk[PB_N] = {};
static uint32_t progAt = 0;          // unix-tijd van de laatste volledige lezing
static uint32_t progSeq = 0;         // telt volledige leesrondes
static int8_t progBusy = -1;         // blok dat nu gelezen wordt
static uint8_t progIdx = 0, progFail = 0;
static uint32_t progStartMs = 0, progLastTry = 0;
static bool progWant = true;
static std::atomic<bool> pDone{false};
static volatile bool pOk = false;
static volatile uint8_t pD[2];
static inline const uint8_t *pb(int b) { return &raw[b][POFS[b]]; }   // 42 programmabytes, zondag eerst

static void onProg(uint32_t, bool ok, const uint8_t *d, uint8_t n, uint8_t) {
  pOk = ok && n >= 2;
  if (pOk) { pD[0] = d[0]; pD[1] = d[1]; }
  pDone = true;
}

// gewenst programma (Loribus leidend) en schrijftaak
struct ProgWant { uint32_t magic; uint8_t lead; uint8_t has[2]; uint8_t pad; uint8_t want[2][42]; };
static ProgWant pw = {0x4C425057, 0, {0, 0}, 0, {}};
static const char *PW_FILE = "/progwant.bin";
static void pwSave() { File f = LittleFS.open(PW_FILE, "w"); if (f) { f.write((const uint8_t *) &pw, sizeof pw); f.close(); } }
struct PWord { uint16_t addr, val; };
static std::vector<PWord> pq;
static int8_t pjBlk = -1;            // blok van de lopende schrijftaak
static uint8_t pjState = 0;          // 0 rust, 1 schrijven, 2 wacht op antwoord, 3 teruglezen, 4 klaar, 5 fout
static uint16_t pjTotal = 0, pjDone = 0;
static uint32_t pjAt = 0, pjSeqStart = 0, pjDoneAt = 0;
static char pjMsg[160] = "";
static bool pjAuto = false;
static std::atomic<bool> pwDone{false};
static volatile bool pwOk = false;
static void onPw(uint32_t, bool ok, const uint8_t *, uint8_t, uint8_t) { pwOk = ok; pwDone = true; }
static uint8_t rewrites[2] = {0, 0};
static uint32_t rewriteDay = 0;
static bool fight[2] = {false, false};
// opdracht vanuit de web-/MQTT-taak; uitvoeren in de hoofdlus
static std::atomic<bool> pReq{false};
static uint8_t pReqBlk = 0, pReqDays[42];
static bool pReqKeep = false;

static bool progValidSun(const uint8_t *p, String &err) {   // 42 bytes, zondag eerst
  static const char *DN[] = {"zo", "ma", "di", "wo", "do", "vr", "za"};
  for (int d = 0; d < 7; d++) {
    int prevEnd = -1; bool unused = false;
    for (int f = 0; f < 3; f++) {
      uint8_t s = p[d * 6 + f * 2], e = p[d * 6 + f * 2 + 1];
      if (s == 0x64 && e == 0x64) { unused = true; continue; }
      char b[96];
      if (unused) { snprintf(b, sizeof b, "%s: blok %d staat na een leeg blok; vul de blokken van voren af.", DN[d], f + 1); err = b; return false; }
      if (s > 0x60 || e > 0x60 || e <= s) { snprintf(b, sizeof b, "%s: blok %d moet een begin vóór het einde hebben (00:00–24:00).", DN[d], f + 1); err = b; return false; }
      if ((int) s < prevEnd) { snprintf(b, sizeof b, "%s: blok %d begint voor het einde van het vorige blok.", DN[d], f + 1); err = b; return false; }
      prevEnd = e;
    }
  }
  return true;
}

// woorden die moeten veranderen om blok b (0 = verwarming, 1 = tapwater) gelijk te maken aan p (zondag eerst)
static void progPlan(int b, const uint8_t *p) {
  pq.clear();
  auto add = [&](int blk) {
    uint8_t nb[44];
    memcpy(nb, raw[blk], 44);
    memcpy(nb + POFS[blk], p, 42);
    for (int i = 0; i < PWORDS[blk]; i++) {
      uint16_t cur = raw[blk][2 * i + 1] << 8 | raw[blk][2 * i], nw = nb[2 * i + 1] << 8 | nb[2 * i];
      if (cur != nw) pq.push_back({(uint16_t) (PBASE[blk] + 2 * i), nw});
    }
  };
  add(b == 0 ? PB_CV : PB_SWW);
  if (b == 0) add(PB_CVCOPY);
  pjBlk = b; pjTotal = pq.size(); pjDone = 0; pjState = pq.empty() ? 3 : 1; pjAt = millis();
  pjSeqStart = progSeq;
  if (pq.empty()) { pjState = 4; pjDoneAt = millis(); snprintf(pjMsg, sizeof pjMsg, "Werkgeheugen had dit programma al; niets geschreven."); }
}

static void progStep() {
  uint32_t ms = millis();
  if (progBusy < 0) {
    uint32_t every = (pw.lead && (pw.has[0] || pw.has[1])) ? 10UL * 60 * 1000 : 30UL * 60 * 1000;
    bool due = progWant || (ms - progLastTry > every);
    if (!due || !loriaOnline || ms < 20000) return;
    if (pjState == 1 || pjState == 2) return;      // eerst de schrijftaak afmaken
    progWant = false;
    progLastTry = ms;
    progBusy = 0; progIdx = 0; progFail = 0;
    pDone = false;
    progStartMs = ms;
    loriaReadOnce(0x870000 | PBASE[0], onProg);
    return;
  }
  if (!pDone) {
    if (ms - progStartMs > 3000) { pDone = true; pOk = false; }   // geen antwoord
    else return;
  }
  pDone = false;
  if (pOk) { raw[progBusy][progIdx * 2] = pD[1]; raw[progBusy][progIdx * 2 + 1] = pD[0]; }
  else progFail++;
  progIdx++;
  if (progIdx >= PWORDS[progBusy]) {
    bool ok = progFail == 0;
    const uint8_t *p = pb(progBusy);
    for (int i = 0; i < 42 && ok; i++) if (p[i] > 0x60 && p[i] != 0x64) ok = false;
    rawOk[progBusy] = ok;
    if (!ok) logf('W', "bediening", "Weekprogramma blok %04X niet goed gelezen (%u fouten)", PBASE[progBusy], progFail);
    if (progBusy + 1 < PB_N) { progBusy++; progIdx = 0; progFail = 0; }
    else {
      progBusy = -1;
      if (rawOk[PB_CV] || rawOk[PB_SWW]) { progAt = time(nullptr); progSeq++; }
      return;
    }
  }
  progStartMs = millis();
  loriaReadOnce(0x870000 | (PBASE[progBusy] + progIdx * 2), onProg);
}

static bool ramEquals(int b, const uint8_t *p) {
  if (!rawOk[b == 0 ? PB_CV : PB_SWW] || memcmp(pb(b == 0 ? PB_CV : PB_SWW), p, 42)) return false;
  if (b == 0 && rawOk[PB_CVCOPY] && memcmp(pb(PB_CVCOPY), p, 42)) return false;
  return true;
}

static bool ctlIdle();
static void progJobStep() {
  uint32_t ms = millis();
  // dagteller herschrijfacties
  uint32_t day = historyTimeValid() ? (uint32_t) (time(nullptr) / 86400) : ms / 86400000UL;
  if (day != rewriteDay) { rewriteDay = day; rewrites[0] = rewrites[1] = 0; fight[0] = fight[1] = false; }
  // nieuwe opdracht
  if (pReq && (pjState == 0 || pjState >= 4) && progBusy < 0) {
    uint8_t b = pReqBlk;
    pReq = false;
    if (!rawOk[b == 0 ? PB_CV : PB_SWW] || (b == 0 && !rawOk[PB_CVCOPY])) { strlcpy(pjMsg, "Programma nog niet (goed) gelezen; probeer het over een minuut.", sizeof pjMsg); pjState = 5; pjBlk = b; pjDoneAt = ms; return; }
    if (pReqKeep) { memcpy(pw.want[b], pReqDays, 42); pw.has[b] = 1; fight[b] = false; pwSave(); }
    pjAuto = false;
    progPlan(b, pReqDays);
    logf('I', "bediening", "Weekprogramma %s naar het werkgeheugen: %u woord(en)", b ? "tapwater" : "verwarming", pjTotal);
    if (pjState == 4) { progWant = true; }
    return;
  }
  // automatisch herschrijven (Loribus leidend)
  if (pw.lead && (pjState == 0 || pjState >= 4) && progBusy < 0 && progSeq && loriaOnline && ms - pjDoneAt > 30000) {
    for (int b = 0; b < 2; b++) {
      if (!pw.has[b] || !rawOk[b == 0 ? PB_CV : PB_SWW] || ramEquals(b, pw.want[b])) continue;
      if (rewrites[b] >= 12) { if (!fight[b]) { fight[b] = true; logf('W', "bediening", "Weekprogramma %s wijkt steeds af (12× vandaag); Loribus stopt tot morgen met terugzetten", b ? "tapwater" : "verwarming"); } continue; }
      rewrites[b]++;
      pjAuto = true;
      progPlan(b, pw.want[b]);
      logf('W', "bediening", "Weekprogramma %s wijkt af (stroomuitval of display?); Loribus zet het terug (%u woord(en), %u× vandaag)", b ? "tapwater" : "verwarming", pjTotal, rewrites[b]);
      return;
    }
  }
  switch (pjState) {
    case 1:                                   // volgend woord schrijven
      if (pq.empty()) { pjState = 3; pjAt = ms; progWant = true; pjSeqStart = progSeq; break; }
      if (!ctlIdle()) break;
      {
        String err;
        pwDone = false;
        PWord w = pq.front();
        if (!loriaWrite87(w.addr, w.val, onPw, err, false, true)) { snprintf(pjMsg, sizeof pjMsg, "Schrijven 87 %04X mislukt: %s", w.addr, err.c_str()); pjState = 5; pjDoneAt = ms; pq.clear(); logf('W', "bediening", "%s", pjMsg); break; }
        pq.erase(pq.begin());
        pjState = 2; pjAt = ms;
      }
      break;
    case 2:
      if (pwDone || ms - pjAt > 3000) { pjDone++; pjState = 1; pjAt = ms; }
      break;
    case 3:                                   // wacht op een volledige nieuwe leesronde en vergelijk
      if (progSeq > pjSeqStart && progBusy < 0) {
        const uint8_t *want = pReqKeep || pjAuto ? pw.want[pjBlk] : pReqDays;
        bool same = ramEquals(pjBlk, want);
        snprintf(pjMsg, sizeof pjMsg, "%s %s: %u woord(en) geschreven, teruggelezen %s", pjBlk ? "Tapwater" : "Verwarming",
                 pjAuto ? "(automatisch teruggezet)" : "", pjTotal, same ? "OK ✓" : "AFWIJKING ✗");
        logf(same ? 'I' : 'W', "bediening", "%s", pjMsg);
        pjState = same ? 4 : 5; pjDoneAt = ms;
      } else if (ms - pjAt > 60000) { strlcpy(pjMsg, "Teruglezen duurde te lang.", sizeof pjMsg); pjState = 5; pjDoneAt = ms; }
      break;
    default: break;
  }
}

// opdracht uit web/MQTT: days = 42 bytes, MAANDAG eerst (zoals de webpagina en MQTT ze geven)
bool ctlProgSet(int blk, const uint8_t *monFirst, bool keep, String &err) {
  if (blk < 0 || blk > 1) { err = "Onbekend programma."; return false; }
  uint8_t sun[42];
  for (int d = 0; d < 7; d++) memcpy(sun + ((d + 1) % 7) * 6, monFirst + d * 6, 6);
  if (!progValidSun(sun, err)) return false;
  if (!writeEnabled) { err = "Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan."; return false; }
  if (!loriaOnline) { err = "Geen verbinding met de Loria."; return false; }
  if (pReq || pjState == 1 || pjState == 2 || pjState == 3) { err = "Er loopt al een programmawijziging; wacht tot die klaar is."; return false; }
  memcpy(pReqDays, sun, 42); pReqBlk = blk; pReqKeep = keep || pw.lead; pReq = true;
  return true;
}
bool ctlProgLead(int lead, String &err) {
  if (lead < 0 || lead > 1) { err = "Kies 0 (display leidend) of 1 (Loribus leidend)."; return false; }
  pw.lead = lead;
  if (!lead) { pw.has[0] = pw.has[1] = 0; }
  else for (int b = 0; b < 2; b++) if (!pw.has[b] && rawOk[b == 0 ? PB_CV : PB_SWW]) { memcpy(pw.want[b], pb(b == 0 ? PB_CV : PB_SWW), 42); pw.has[b] = 1; }
  fight[0] = fight[1] = false;
  pwSave();
  logf('I', "bediening", "Weekprogramma's: %s leidend", lead ? "Loribus" : "display");
  return true;
}

// programma als korte tekst, maandag eerst, gelijke opeenvolgende dagen samengevoegd: "ma-vr 06:00-22:00; za-zo 08:00-23:00"
String ctlProgCompact(int blk) {
  static const char *DN[] = {"ma", "di", "wo", "do", "vr", "za", "zo"};
  int rb = blk == 0 ? PB_CV : PB_SWW;
  if (!rawOk[rb]) return "";
  auto dayTxt = [&](int d) {
    const uint8_t *p = pb(rb) + ((d + 1) % 7) * 6;
    String t;
    for (int f = 0; f < 3; f++) {
      uint8_t s = p[f * 2], e = p[f * 2 + 1];
      if (s > 0x60 || e > 0x60 || e <= s) continue;
      char b[16]; snprintf(b, sizeof b, "%02d:%02d-%02d:%02d", s / 4, s % 4 * 15, e / 4, e % 4 * 15);
      if (t.length()) t += ',';
      t += b;
    }
    return t.length() ? t : String("geen");
  };
  String out;
  int d = 0;
  while (d < 7) {
    String t = dayTxt(d);
    int e = d;
    while (e + 1 < 7 && dayTxt(e + 1) == t) e++;
    if (out.length()) out += "; ";
    out += DN[d];
    if (e > d) { out += '-'; out += DN[e]; }
    out += ' '; out += t;
    d = e + 1;
  }
  return out;
}

// tekst → 42 bytes maandag eerst. Vorm: "ma-vr 06:00-09:00,17:00-22:00; za,zo 08:00-23:00" of "06:00-22:00" (hele week)
// of "geen" (geen comfortblok). Niet genoemde dagen houden het huidige programma.
bool ctlProgParse(int blk, const String &txt, uint8_t *out, String &err) {
  static const char *DN[] = {"ma", "di", "wo", "do", "vr", "za", "zo"};
  int rb = blk == 0 ? PB_CV : PB_SWW;
  if (!rawOk[rb]) { err = "Programma nog niet gelezen."; return false; }
  for (int d = 0; d < 7; d++) memcpy(out + d * 6, pb(rb) + ((d + 1) % 7) * 6, 6);
  String all = txt; all.trim(); all.toLowerCase();
  if (!all.length()) { err = "Lege tekst."; return false; }
  int pos = 0;
  while (pos <= (int) all.length()) {
    int semi = all.indexOf(';', pos); if (semi < 0) semi = all.length();
    String grp = all.substring(pos, semi); grp.trim(); pos = semi + 1;
    if (!grp.length()) continue;
    bool days[7] = {}; String times = grp;
    int sp = grp.indexOf(' ');
    bool hasDays = grp.length() >= 2 && isalpha((unsigned char) grp[0]) && grp != "geen" && grp != "uit";
    if (hasDays) {
      String ds = sp < 0 ? grp : grp.substring(0, sp); times = sp < 0 ? String("geen") : grp.substring(sp + 1); times.trim();
      int p2 = 0;
      while (p2 <= (int) ds.length()) {
        int c = ds.indexOf(',', p2); if (c < 0) c = ds.length();
        String tok = ds.substring(p2, c); p2 = c + 1;
        int dash = tok.indexOf('-');
        auto di = [&](const String &x) { for (int i = 0; i < 7; i++) if (x == DN[i]) return i; return -1; };
        int a = di(dash < 0 ? tok : tok.substring(0, dash)), b2 = dash < 0 ? a : di(tok.substring(dash + 1));
        if (a < 0 || b2 < 0) { err = "Onbekende dag in \"" + tok + "\" (gebruik ma di wo do vr za zo)."; return false; }
        for (int i = a;; i = (i + 1) % 7) { days[i] = true; if (i == b2) break; }
      }
    } else for (int i = 0; i < 7; i++) days[i] = true;
    uint8_t ph[6] = {0x64, 0x64, 0x64, 0x64, 0x64, 0x64};
    if (times != "geen" && times != "uit" && times != "-") {
      int n = 0, p3 = 0;
      while (p3 <= (int) times.length()) {
        int c = times.indexOf(',', p3); if (c < 0) c = times.length();
        String tok = times.substring(p3, c); tok.trim(); p3 = c + 1;
        if (!tok.length()) continue;
        int h1, m1, h2, m2;
        if (sscanf(tok.c_str(), "%d:%d-%d:%d", &h1, &m1, &h2, &m2) != 4 || m1 % 15 || m2 % 15 || h1 < 0 || h2 > 24 || (h2 == 24 && m2) || m1 > 45 || m2 > 45) { err = "Tijd \"" + tok + "\" ongeldig (hh:mm-hh:mm, per kwartier)."; return false; }
        if (n >= 3) { err = "Maximaal 3 comfortblokken per dag."; return false; }
        ph[n * 2] = h1 * 4 + m1 / 15; ph[n * 2 + 1] = h2 * 4 + m2 / 15; n++;
      }
    }
    for (int i = 0; i < 7; i++) if (days[i]) memcpy(out + i * 6, ph, 6);
  }
  return true;
}

// dag d (0 = maandag) fase f: start/eind in kwartieren; false = niet gebruikt. Plek in het blok: zondag eerst.
static bool phaseOf(int blk, int d, int f, int &s, int &e) {
  const uint8_t *p = pb(blk == 0 ? PB_CV : PB_SWW) + ((d + 1) % 7) * 6 + f * 2;
  if (p[0] == 0x64 || p[1] == 0x64 || p[0] > 0x60 || p[1] > 0x60 || p[1] <= p[0]) return false;
  s = p[0]; e = p[1];
  return true;
}
static bool inComfort(int blk, int d, int q) {
  int s, e;
  for (int f = 0; f < 3; f++) if (phaseOf(blk, d, f, s, e) && q >= s && q < e) return true;
  return false;
}
// tijd volgens de Loria (klok + weekdag), anders Loribus
static bool loriaNow(int &dow, int &minute) {
  float k = rv("klok"), w = rv("weekdag");
  if (!isnan(k) && !isnan(w) && w >= 1 && w <= 7) { dow = (int) w - 1; minute = (int) k / 100 * 60 + (int) k % 100; return true; }
  if (!historyTimeValid()) return false;
  time_t t = time(nullptr); struct tm tm; localtime_r(&t, &tm);
  dow = (tm.tm_wday + 6) % 7; minute = tm.tm_hour * 60 + tm.tm_min;
  return true;
}
static String hhmm(int q) { char b[8]; snprintf(b, sizeof b, "%02d:%02d", q / 4, q % 4 * 15); return b; }

const char *ctlModeName(int m) {
  switch (m) { case 0: return "Uit"; case 1: return "Afwezig"; case 2: return "Eco"; case 3: return "Comfort"; case 4: return "PROG"; default: return "?"; }
}

String ctlProgText(bool sww) {
  float m = rv(sww ? "modus_tapwater" : "modus_cv");
  if (isnan(m)) return "onbekend";
  int mode = (int) m;
  auto deg = [](const char *name, const char *reg, int dec) -> String {
    float x = rv(reg);
    if (isnan(x)) return String(name);
    String v(x, dec);
    v.replace('.', ',');
    return String(name) + " " + v + " °C";
  };
  String comfortTxt = sww ? deg("comfort", "sww_comfort", 0) : deg("comfort", "kamer_comfort", 1);
  String ecoTxt = sww ? deg("eco", "sww_eco", 0) : deg("eco", "kamer_eco", 1);
  if (mode == 0) return "Uit";
  if (mode == 1) return "Afwezig";
  if (mode == 2) return String("Eco (vast) · ") + ecoTxt;
  if (mode == 3) return String("Comfort (vast) · ") + comfortTxt;
  if (mode != 4) return "onbekend";
  int blk = sww ? 1 : 0, dow, mi;
  if (!rawOk[blk == 0 ? PB_CV : PB_SWW] || !loriaNow(dow, mi)) return "PROG";
  int q = mi / 15;
  bool now = inComfort(blk, dow, q);
  // volgende wissel zoeken, tot 7 dagen vooruit
  for (int step = 1; step <= 7 * 96; step++) {
    int qq = q + step, dd = (dow + qq / 96) % 7, qd = qq % 96;
    if (inComfort(blk, dd, qd) != now) {
      String when = hhmm(qd);
      if (qq / 96 == 1) when = "morgen " + when;
      else if (qq / 96 > 1) { static const char *DN[] = {"ma", "di", "wo", "do", "vr", "za", "zo"}; when = String(DN[dd]) + " " + when; }
      return String("PROG · ") + (now ? comfortTxt : ecoTxt) + " tot " + when + ", daarna " + (now ? ecoTxt : comfortTxt);
    }
  }
  return String("PROG · ") + (now ? comfortTxt + " (hele week)" : ecoTxt + " (hele week)");
}

// ------------------------------------------------------------------ schrijven
enum class CSt : uint8_t { IDLE, READ, WRITE, WAIT, BACK, DONE, ERROR };
static CSt cst = CSt::IDLE;
static const WDef *cdef = nullptr;
static float cVal = NAN;
static bool cRem = true, cForce = false;
static uint16_t cOld = 0, cNew = 0, cBack = 0;
static uint32_t cAt = 0, cDoneAt = 0;
static char cMsg[160] = "", cResult[16] = "";
static std::atomic<uint32_t> jobSeq{0};
uint32_t ctlJobSeq() { return jobSeq; }
static std::atomic<bool> cbDone{false};
static volatile bool cbOk = false;
static volatile uint8_t cbD[2], cbN = 0;
static void onCb(uint32_t, bool ok, const uint8_t *d, uint8_t n, uint8_t) {
  cbOk = ok; cbN = n;
  if (ok && n >= 2) { cbD[0] = d[0]; cbD[1] = d[1]; }
  cbDone = true;
}
static bool ctlIdle() { return cst == CSt::IDLE || cst == CSt::DONE || cst == CSt::ERROR; }
static void cFail(const char *m) { strlcpy(cMsg, m, sizeof cMsg); strlcpy(cResult, "FOUT", sizeof cResult); cst = CSt::ERROR; cDoneAt = millis(); jobSeq++; logf('W', "bediening", "%s", m); }

// force = automatische actie met eigen toestemming (terugzetten na vervallen blokstook): "Schrijven toestaan" hoeft niet aan
static bool startWrite(const char *key, float v, bool rem, String &err, bool force = false) {
  if (cst != CSt::IDLE && cst != CSt::DONE && cst != CSt::ERROR) { err = "Er loopt al een schrijfactie; wacht tot die klaar is."; return false; }
  const WDef *d = nullptr;
  for (auto &w : WDEFS) if (!strcmp(w.key, key)) d = &w;
  if (!d) { err = "Onbekende instelling."; return false; }
  if ((d->byteSel == 3 || d->byteSel == 4) && !isnan(v) && v != 0 && v != 1) { err = "Alleen 0 of 1."; return false; }
  if (!strcmp(key, "par71") && !isnan(v) && v != 0 && v != 1) { err = "Alleen 0 (handmatig) of 1 (automatisch)."; return false; }
  if (isnan(v) || v < d->lo || v > d->hi) { char b[80]; snprintf(b, sizeof b, "Waarde buiten het bereik %g–%g.", d->lo, d->hi); err = b; return false; }
  if ((!strcmp(key, "modus_cv") || !strcmp(key, "modus_tapwater")) && !((int) v == 0 || (int) v == 2 || (int) v == 3 || (int) v == 4)) { err = "Kies Uit, Eco, Comfort of PROG."; return false; }
  if (!strcmp(key, "sww_eco") && !isnan(rv("sww_comfort")) && v > rv("sww_comfort")) { err = "Eco mag niet hoger zijn dan comfort."; return false; }
  if (!strcmp(key, "kamer_eco") && !isnan(rv("kamer_comfort")) && v > rv("kamer_comfort") + 0.01f) { err = "Eco mag niet hoger zijn dan comfort."; return false; }
  if (!strcmp(key, "kamer") && !isnan(rv("kamer_eco")) && v < rv("kamer_eco") - 0.01f) { err = "Comfort mag niet lager zijn dan eco."; return false; }
  if (!strcmp(key, "sww_comfort") && !isnan(rv("sww_eco")) && v < rv("sww_eco")) { err = "Comfort mag niet lager zijn dan eco."; return false; }
  if (!writeEnabled && !force) { err = "Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan."; return false; }
  if (!loriaOnline) { err = "Geen verbinding met de Loria."; return false; }
  if (!wrCheck(d->addr, rem, 0, err)) return false;
  cdef = d; cVal = v; cRem = rem; cForce = force;
  cMsg[0] = cResult[0] = 0;
  cbDone = false;
  cst = CSt::READ;
  cAt = millis();
  loriaReadOnce(0x870000 | d->addr, onCb);
  return true;
}

static void writeStep() {
  uint32_t el = millis() - cAt;
  switch (cst) {
    case CSt::READ:
      if (!cbDone) { if (el > 3000) cFail("Geen antwoord bij het lezen van de huidige waarde."); break; }
      cbDone = false;
      if (!cbOk || cbN < 2) { cFail("Huidige waarde niet leesbaar; niets geschreven."); break; }
      {
        // antwoord [adres+1, adres] → woord (little-endian in het geheugen) = d0·256 + d1
        cOld = cbD[0] << 8 | cbD[1];
        uint16_t raw = (uint16_t) (int16_t) lroundf(cVal * cdef->scale);   // negatief (verschuiving) → twee-complement
        if (cdef->byteSel == 3) cNew = raw ? (cOld | cdef->mask) : (cOld & ~cdef->mask);   // één bit; de rest blijft
        else if (cdef->byteSel == 4) cNew = (cOld & 0xFF00) | (raw ? 0xFF : 0x00);      // 00/FF-schakelaar in de lage byte
        else if (cdef->byteSel == 2) cNew = (cOld & 0xFF0F) | (raw & 0x0F) << 4;   // pompstand: lage nibble en hoge byte behouden
        else if (cdef->byteSel == 0) cNew = (cOld & 0xFF00) | (raw & 0xFF);
        else if (cdef->byteSel == 1) cNew = (cOld & 0x00FF) | (raw & 0xFF) << 8;
        else cNew = raw;
        if (cNew == cOld) {
          snprintf(cMsg, sizeof cMsg, "Al ingesteld (87 %04X = 0x%04X); niet geschreven.", cdef->addr, cOld);
          strlcpy(cResult, "GELIJK", sizeof cResult);
          cst = CSt::DONE; cDoneAt = millis(); jobSeq++;
          break;
        }
        String err;
        cbDone = false;
        if (!loriaWrite87(cdef->addr, cNew, onCb, err, cRem, cForce)) { cFail(err.c_str()); break; }
        cst = CSt::WRITE; cAt = millis();
      }
      break;
    case CSt::WRITE:
      if (cbDone || el > 3000) { cbDone = false; cst = CSt::WAIT; cAt = millis(); }
      break;
    case CSt::WAIT:
      if (el > 500) { cbDone = false; cst = CSt::BACK; cAt = millis(); loriaReadOnce(0x870000 | cdef->addr, onCb); }
      break;
    case CSt::BACK:
      if (!cbDone && el < 3000) break;
      {
        bool ok = cbDone && cbOk && cbN >= 2;
        cbDone = false;
        cBack = ok ? (cbD[0] << 8 | cbD[1]) : 0;
        bool same = ok && cBack == cNew;
        strlcpy(cResult, same ? "OK" : "AFWIJKING", sizeof cResult);
        snprintf(cMsg, sizeof cMsg, "%s: 87 %04X 0x%04X → 0x%04X, teruggelezen %s%s", cdef->key, cdef->addr, cOld, cNew,
                 ok ? String(cBack, HEX).c_str() : "mislukt", same ? " ✓" : " ✗");
        logf(same ? 'I' : 'W', "bediening", "%s = %g: 87 %04X 0x%04X → 0x%04X, terug 0x%04X → %s", cdef->key, cVal, cdef->addr, cOld, cNew, cBack, cResult);
        loriaPollNow(cdef->reg);
        cst = CSt::DONE; cDoneAt = millis(); jobSeq++;
      }
      break;
    default: break;
  }
}

// ------------------------------------------------------------------ nu opwarmen
struct Heat { uint32_t magic; uint8_t active, phase, prev; uint32_t since; };   // phase 1 = wacht op start, 2 = lading loopt, 3 = terugzetten
static Heat heat = {0x4C424854, 0, 0, 4, 0};
static const char *HEAT_FILE = "/heatnow.bin";
static void heatSave() { File f = LittleFS.open(HEAT_FILE, "w"); if (f) { f.write((const uint8_t *) &heat, sizeof heat); f.close(); } }
static uint32_t heatPhaseMs = 0;

static void heatStep() {
  if (!heat.active) return;
  uint32_t ms = millis();
  float mode = rv("modus_tapwater");
  if (heat.phase == 1) {                 // comfort geschreven; wacht tot de lading begint (max. 20 min)
    if (der.sww) { heat.phase = 2; heatPhaseMs = ms; heatSave(); logf('I', "bediening", "Nu opwarmen: lading loopt"); }
    else if (ms - heatPhaseMs > 20UL * 60 * 1000) { heat.phase = 3; logf('I', "bediening", "Nu opwarmen: geen lading gestart (al warm genoeg?); terugzetten"); }
  } else if (heat.phase == 2) {          // lading klaar of te lang (3 uur)
    if (!der.sww && ms - heatPhaseMs > 60000) { heat.phase = 3; logf('I', "bediening", "Nu opwarmen: lading klaar; terugzetten"); }
    else if (ms - heatPhaseMs > 3UL * 3600 * 1000) { heat.phase = 3; logf('W', "bediening", "Nu opwarmen: lading duurt langer dan 3 uur; terugzetten"); }
  }
  if (heat.phase == 3 && (cst == CSt::IDLE || cst == CSt::DONE || cst == CSt::ERROR) && loriaOnline) {
    static uint32_t lastTry = 0;
    if (ms - lastTry < 60000 && lastTry) return;
    lastTry = ms;
    if (!isnan(mode) && (int) mode == heat.prev) { heat.active = 0; heat.phase = 0; heatSave(); logf('I', "bediening", "Nu opwarmen klaar; tapwaterstand %s", ctlModeName(heat.prev)); return; }
    String err;   // terugzetten mag altijd (de gebruiker heeft "nu opwarmen" zelf gestart): force
    if (startWrite("modus_tapwater", heat.prev, false, err, true)) logf('I', "bediening", "Nu opwarmen: tapwaterstand terug naar %s", ctlModeName(heat.prev));
    else logf('W', "bediening", "Nu opwarmen: terugzetten mislukt: %s (nieuwe poging over 1 min)", err.c_str());
  }
}

// ------------------------------------------------------------------ antilegionella: element tapwater tijdelijk vrijgeven (1.18.5)
// Par. 73 laat de Loria elke vrijdag om 03:00 een antilegionellacyclus draaien met het elektrische element (handleiding
// Loria duo 6000); dat werkt alleen met par. 8 = 0. Staat par. 8 op 1, dan zet Loribus hem vrijdag tussen 02:30 en 06:00
// op 0 en na de cyclus terug op 1: vanaf 04:00 zodra tapwaterlading, element vat en bijverwarming 15 min uit zijn en er sinds 03:00
// iets gebeurd is, anders vanaf 06:00; uiterlijk 09:00 (de Loria breekt een tapwaterlading na 6 uur af, fout 67).
// Tijd volgens de klok van de Loria. Twee EEPROM-schrijfacties per week (ca. 2100 in 20 jaar). Eigen toestemming via
// de instelling leg_auto (force): "Schrijven toestaan" hoeft niet aan. Toestand op LittleFS, zodat een herstart
// tijdens het venster par. 8 niet op 0 laat staan.
struct Leg { uint32_t magic; uint8_t state, activity, tries; uint32_t since; };   // state 0 = niets, 1 = door Loribus vrijgegeven, 2 = klaar deze vrijdag
static Leg leg = {0x4C424C47, 0, 0, 0, 0};
static const char *LEG_FILE = "/legp8.bin";
static String legErr;
static uint32_t legQuietMs = 0, legTryMs = 0;
static void legSave() { File f = LittleFS.open(LEG_FILE, "w"); if (f) { f.write((const uint8_t *) &leg, sizeof leg); f.close(); } }
String ctlLegError() { return legErr; }

static void legStep() {
  uint32_t ms = millis();
  static uint32_t last = 0;
  if (last && ms - last < 10000) return;
  last = ms;
  int dow = 0, mn = 0;
  bool tOk = loriaNow(dow, mn);
  bool fri = tOk && dow == 4;
  float p73 = rv("par73"), p8 = rv("par8"), bv = rv("bijverwarming");
  if (leg.state == 2) { if (tOk && !fri) { leg.state = 0; legErr = ""; legSave(); } return; }
  if (leg.state == 0) {
    if (tOk && !fri) legErr = "";                                       // een mislukte poging blijft de hele vrijdag gemeld
    if (!cfg.legAuto || !fri || mn < 150 || mn >= 360) return;          // vrijdag 02:30–06:00
    if (!(p73 == 1 && p8 == 1)) return;                                // ook niet bij nog onbekende waarden
    if (!ctlIdle() || !loriaOnline) return;
    String err;
    if (startWrite("par8", 0, false, err, true)) {
      leg.state = 1; leg.activity = 0; leg.tries = 1; leg.since = time(nullptr); legQuietMs = 0; legTryMs = ms; legErr = "";
      legSave();
      logf('I', "bediening", "Antilegionella: element tapwater (par. 8) tijdelijk vrijgegeven voor de cyclus van vrijdag 03:00");
    } else if (legErr != "vrijgeven mislukt: " + err) {
      legErr = "vrijgeven mislukt: " + err;
      logf('W', "bediening", "Antilegionella: par. 8 vrijgeven mislukt: %s", err.c_str());
    }
    return;
  }
  // state 1: par. 8 door Loribus op 0 gezet
  // 1.18.20: ook het element in het vat (87 F68A) telt. Op 18 dec ging de klep om 03:38 al terug naar CV terwijl het
  // element nog tot 04:00 het vat opwarmde; zonder deze regel zette Loribus par. 8 om 04:00 terug en brak de cyclus af.
  bool busy = der.sww || der.dhwEl || (!isnan(bv) && (int) bv == 83);
  if (fri && mn >= 180) {                                               // vanaf 03:00: cyclus volgen
    if (busy) { leg.activity = 1; legQuietMs = 0; }
    else if (!legQuietMs) legQuietMs = ms ? ms : 1;
  }
  bool quiet = legQuietMs && ms - legQuietMs >= 15UL * 60 * 1000;
  const char *why = nullptr;
  if (!cfg.legAuto) why = "automaat uitgezet";
  else if (p73 == 0) why = "par. 73 uitgezet";
  else if (tOk && !fri) why = "geen vrijdag meer";
  else if (fri && mn >= 540) why = "09:00 bereikt";
  else if (fri && quiet && leg.activity && mn >= 240) why = "cyclus klaar";
  else if (fri && quiet && mn >= 360) why = "06:00 bereikt";
  if (!why) {
    // schrijven niet gelukt (teruggelezen 1)? Vóór 03:00 nog twee keer proberen; daarna niet meer (dan heeft iemand anders hem gezet)
    if (p8 == 1 && fri && mn < 180 && ms - legTryMs > 120000 && ctlIdle() && loriaOnline) {
      if (leg.tries >= 3) { legErr = "par. 8 blijft op 1 staan"; return; }
      String err;
      legTryMs = ms; leg.tries++;
      if (!startWrite("par8", 0, false, err, true)) legErr = "vrijgeven mislukt: " + err;
    } else if (p8 == 1 && fri && mn >= 180 && ms - legTryMs > 120000) {
      leg.state = 2; legSave();
      logf('I', "bediening", "Antilegionella: par. 8 staat weer op 1 (niet door Loribus); automaat klaar voor vandaag");
    }
    return;
  }
  if (p8 == 1) {                                                        // al terug (teruggelezen)
    leg.state = (tOk && !fri) ? 0 : 2; legErr = ""; legSave();
    logf('I', "bediening", "Antilegionella: element tapwater weer verboden (par. 8 = 1; %s)", why);
    return;
  }
  if (!ctlIdle() || !loriaOnline || (legTryMs && ms - legTryMs < 60000)) return;
  legTryMs = ms;
  String err;
  if (startWrite("par8", 1, false, err, true)) logf('I', "bediening", "Antilegionella: par. 8 terug naar 1 (%s)", why);
  else { legErr = "terugzetten mislukt: " + err; logf('W', "bediening", "Antilegionella: par. 8 terugzetten mislukt: %s (nieuwe poging over 1 min)", err.c_str()); }
}

// ------------------------------------------------------------------ automatische schrijfwachtrij
// Seizoensprofielen zijn verwijderd in 1.15.2 (comfort/eco/stand alleen nog via de Bediening of het display).
// Wat blijft: stond de oude blokstook aan in een heel oude versie, dan één keer het basissetpoint terugzetten.
struct Pend { const char *key; float v; };
static std::vector<Pend> pend;                 // wachtrij automatische schrijfacties (alleen hoofdlus)
static bool legacyDone = false;

static void autoStep() {
  uint32_t ms = millis();
  // wachtrij afwerken (één tegelijk; gelijke waarden worden niet geschreven)
  if (!pend.empty() && (cst == CSt::IDLE || cst == CSt::DONE || cst == CSt::ERROR) && loriaOnline && ms - cDoneAt > 3000) {
    Pend p = pend.front();
    pend.erase(pend.begin());
    String err;
    if (!startWrite(p.key, p.v, false, err, true)) logf('W', "bediening", "%s = %g niet geschreven: %s", p.key, p.v, err.c_str());
  }
  if (cfg.bsLegacyWasOn && !legacyDone && loriaOnline && pend.empty()) {
    float cur = rv("kamer_comfort");
    if (!isnan(cur)) {
      legacyDone = true;
      cfg.bsLegacyWasOn = false;
      if (fabsf(cur - cfg.bsBase) > 0.01f) { pend.push_back({"kamer", cfg.bsBase}); logf('I', "bediening", "Blokstook vervallen: kamersetpoint terug naar %.1f °C", cfg.bsBase); }
    }
  }
}

// ------------------------------------------------------------------ klokcontrole
// De Loria-klok (C4 77 86 uur/minuut, C4 77 79 maand/dag, C4 77 76 jaar) loopt los van de netwerktijd. In gebied 87 was
// hij niet te zetten (29 nov 2026); volgens LacsapOV wel met 42 C4 77 86/79/76. Vanaf 1.16.1 te testen in Expert
// (gebied C4, waarde "nu"). Loribus vergelijkt en meldt; automatisch zetten pas na een geslaagde test.
static int32_t clkDiff = INT32_MIN;   // minuten: Loria − netwerktijd
static char clkLoria[32] = "", clkNet[24] = "";
static void clockStep() {
  static uint32_t last = 0;
  uint32_t ms = millis();
  if (ms - last < 60000 && last) return;
  last = ms;
  float k = rv("klok"), md = rv("maanddag"), y = rv("jaar");
  if (isnan(k) || isnan(md) || isnan(y) || !historyTimeValid()) { clkDiff = INT32_MIN; alertSet(AL_CLOCK, false, ""); return; }
  time_t now = time(nullptr);
  struct tm nt; localtime_r(&now, &nt);
  int hh = (int) k / 100, mm = (int) k % 100, mon = (int) md / 100, day = (int) md % 100;
  if (hh > 23 || mm > 59 || mon < 1 || mon > 12 || day < 1 || day > 31 || y < 2020 || y > 2099) { clkDiff = INT32_MIN; return; }
  struct tm lt = {};
  lt.tm_year = (int) y - 1900; lt.tm_mon = mon - 1; lt.tm_mday = day; lt.tm_hour = hh; lt.tm_min = mm; lt.tm_isdst = -1;
  time_t lo = mktime(&lt);
  int32_t diff = (int32_t) ((lo - now) / 60);
  // datum wordt minder vaak gelezen: rond middernacht een dag speling
  if (diff > 720) diff -= 1440; else if (diff < -720 && diff > -2160) diff += 1440;
  clkDiff = diff;
  snprintf(clkLoria, sizeof clkLoria, "%02d-%02d-%04d %02d:%02d", day, mon, (int) y, hh, mm);
  strftime(clkNet, sizeof clkNet, "%d-%m-%Y %H:%M", &nt);
  bool off = cfg.alClockMin > 0 && abs(diff) > cfg.alClockMin;
  char b[160];
  snprintf(b, sizeof b, "Loria %s, netwerktijd %s (%+ld min); zet de klok op het display of via Expert (C4 7786 = nu)", clkLoria, clkNet, (long) diff);
  alertSet(AL_CLOCK, off, b);
}

// ------------------------------------------------------------------ algemeen
void ctlBegin() {
  {
    File f = LittleFS.open(PW_FILE, "r");
    if (f) { ProgWant t; if (f.read((uint8_t *) &t, sizeof t) == sizeof t && t.magic == 0x4C425057) pw = t; f.close(); }
  }
  if (LittleFS.exists("/season.bin")) LittleFS.remove("/season.bin");   // seizoensprofielen vervallen (1.15.2)
  {
    File g = LittleFS.open(LEG_FILE, "r");
    if (g) {
      Leg l;
      if (g.read((uint8_t *) &l, sizeof l) == sizeof l && l.magic == 0x4C424C47) {
        leg = l;
        if (leg.state == 1) logf('W', "bediening", "Antilegionella: par. 8 stond tijdelijk op 0 tijdens de herstart; Loribus zet hem na de cyclus terug");
      }
      g.close();
    }
  }
  File f = LittleFS.open(HEAT_FILE, "r");
  if (f) {
    Heat h;
    if (f.read((uint8_t *) &h, sizeof h) == sizeof h && h.magic == 0x4C424854 && h.active) {
      heat = h;
      heat.phase = 3;                  // na een herstart: meteen terugzetten
      logf('W', "bediening", "Nu opwarmen was bezig tijdens de herstart; tapwaterstand gaat terug naar %s", ctlModeName(heat.prev));
    }
    f.close();
  }
}

void ctlLoop() {
  progStep();
  progJobStep();
  writeStep();
  clockStep();
  heatStep();
  legStep();
  autoStep();
}

bool ctlCmd(const String &action, const String &key, float value, String &err) {
  if (action == "refresh") {
    progWant = true;
    for (const char *k : {"modus_cv", "modus_tapwater", "kamer_comfort", "kamer_eco", "sww_comfort", "sww_eco", "stooklijn_helling", "max_aanvoer", "ruimtevoeler", "pompstand", "gewenste_kamer", "sww_setpoint", "stooklijn_verschuiving", "par7", "par8", "par71", "par73"}) loriaPollNow(k);
    return true;
  }
  if (action == "write") return startWrite(key.c_str(), value, true, err);
  if (action == "heat_now") {
    if (heat.active) { err = "Nu opwarmen loopt al."; return false; }
    float m = rv("modus_tapwater");
    if (isnan(m)) { err = "Tapwaterstand nog niet gelezen; probeer het over een minuut."; return false; }
    if ((int) m == 0) { err = "Tapwater staat uit; zet eerst een stand aan."; return false; }
    if ((int) m == 3) { err = "Tapwater staat al op comfort."; return false; }
    if (!startWrite("modus_tapwater", 3, false, err)) return false;
    heat.active = 1; heat.phase = 1; heat.prev = (uint8_t) m; heat.since = time(nullptr);
    heatPhaseMs = millis();
    heatSave();
    logf('I', "bediening", "Nu opwarmen: tapwater op comfort, daarna terug naar %s", ctlModeName(heat.prev));
    return true;
  }
  if (action == "heat_stop") {
    if (!heat.active) { err = "Nu opwarmen loopt niet."; return false; }
    heat.phase = 3;
    return true;
  }
  err = "Onbekende actie.";
  return false;
}

String ctlJobResultJson() {
  JsonDocument d;
  d["key"] = cdef ? cdef->key : "";
  d["value"] = cVal;
  d["result"] = cResult;
  d["msg"] = cMsg;
  d["t"] = (uint32_t) time(nullptr);
  String s;
  serializeJson(d, s);
  return s;
}

int ctlModeFromText(const String &in) {
  String s = in;
  s.trim(); s.toLowerCase();
  if (s == "uit" || s == "off" || s == "0") return 0;
  if (s == "eco" || s == "2") return 2;
  if (s == "comfort" || s == "3") return 3;
  if (s == "prog" || s == "auto" || s == "4") return 4;
  return -1;
}

void ctlJson(String &out, bool full) {
  JsonDocument d;
  auto num = [&](JsonObject o, const char *k, const char *reg) { float x = rv(reg); if (isnan(x)) o[k] = nullptr; else o[k] = x; };
  JsonObject cv = d["cv"].to<JsonObject>();
  num(cv, "mode", "modus_cv");
  cv["txt"] = ctlProgText(false);
  JsonObject sw = d["sww"].to<JsonObject>();
  num(sw, "mode", "modus_tapwater");
  sw["txt"] = ctlProgText(true);
  JsonObject h = d["heat_now"].to<JsonObject>();
  h["active"] = (bool) heat.active;
  h["phase"] = heat.phase;
  h["prev"] = ctlModeName(heat.prev);
  if (heat.active) h["since"] = heat.since;
  JsonObject lg = d["leg"].to<JsonObject>();
  lg["auto"] = cfg.legAuto;
  lg["state"] = leg.state == 1 ? "vrijgegeven" : leg.state == 2 ? "klaar" : "wacht";
  if (leg.state == 1) lg["since"] = leg.since;
  if (legErr.length()) lg["err"] = legErr;
  static const char *names[] = {"idle", "read", "write", "wait", "back", "done", "error"};
  JsonObject j = d["job"].to<JsonObject>();
  j["state"] = names[(int) cst];
  if (cdef) j["key"] = cdef->key;
  j["result"] = cResult;
  j["msg"] = cMsg;
  j["ago"] = cDoneAt ? (int) ((millis() - cDoneAt) / 1000) : -1;
  {
    JsonObject c = d["clock"].to<JsonObject>();
    c["loria"] = clkLoria; c["net"] = clkNet;
    if (clkDiff == INT32_MIN) c["diff_min"] = nullptr; else c["diff_min"] = clkDiff;
    c["limit_min"] = cfg.alClockMin;
  }
  if (full) {
    JsonObject p = d["prog"].to<JsonObject>();
    { String w; wrStatusJson(w); JsonDocument wd; deserializeJson(wd, w); d["writes"] = wd; }
    p["at"] = progAt;
    p["busy"] = progBusy >= 0;
    p["order"] = "ma-zo";                 // arrays: maandag eerst (in de Loria staat zondag eerst)
    auto monFirst = [&](JsonArray a, const uint8_t *sun) { for (int dd = 0; dd < 7; dd++) for (int i = 0; i < 6; i++) a.add(sun[((dd + 1) % 7) * 6 + i]); };
    static const char *KEY[PB_N] = {"cv", "sww", "cv_copy", "cv_eep", "sww_eep"};
    for (int b = 0; b < PB_N; b++) { JsonArray a = p[KEY[b]].to<JsonArray>(); if (rawOk[b]) monFirst(a, pb(b)); }
    p["lead"] = pw.lead;
    for (int b = 0; b < 2; b++) {
      JsonObject w = p[b ? "want_sww" : "want_cv"].to<JsonObject>();
      w["has"] = (bool) pw.has[b];
      if (pw.has[b]) { JsonArray a = w["days"].to<JsonArray>(); monFirst(a, pw.want[b]); w["same"] = ramEquals(b, pw.want[b]); }
      w["rewrites"] = rewrites[b];
      w["fight"] = fight[b];
      int rb = b ? PB_SWW : PB_CV, eb = b ? PB_SWWEEP : PB_CVEEP;
      if (rawOk[rb] && rawOk[eb]) p[b ? "sww_display_diff" : "cv_display_diff"] = memcmp(pb(rb), pb(eb), 42) != 0;
    }
    if (rawOk[PB_CV] && rawOk[PB_CVCOPY]) p["cv_copy_diff"] = memcmp(pb(PB_CV), pb(PB_CVCOPY), 42) != 0;
    if (rawOk[PB_CV]) p["dagkeuze_cv"] = raw[PB_CV][43];
    if (rawOk[PB_SWW]) p["dagkeuze_sww"] = raw[PB_SWW][43];
    static const char *JS[] = {"idle", "write", "write", "verify", "done", "error"};
    JsonObject j2 = p["job"].to<JsonObject>();
    j2["state"] = JS[pjState];
    if (pjBlk >= 0) j2["blk"] = pjBlk ? "sww" : "cv";
    j2["done"] = pjDone; j2["total"] = pjTotal; j2["msg"] = pjMsg;
    j2["ago"] = pjDoneAt ? (int) ((millis() - pjDoneAt) / 1000) : -1;
    int dow, mi;
    if (loriaNow(dow, mi)) { p["dow"] = dow; p["min"] = mi; }
    JsonObject lim = d["limits"].to<JsonObject>();
    for (auto &w : WDEFS) { JsonArray a = lim[w.key].to<JsonArray>(); a.add(w.lo); a.add(w.hi); }
  }
  serializeJson(d, out);
}
