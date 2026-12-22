// Expert: één 16-bit waarde schrijven naar 87 <adres> (alleen 8131–8300), achter een code.
// 1.16.1: ook de klok in gebied C4 (alleen 7786 uur/minuut, 7779 maand/dag, 7776 jaar), met "nu" = netwerktijd.
// 1.16.2: testen minimale draaitijd: zes adressen in het werkgeheugen (87 F275, F4B5, FCD0; C6 150F, 1504; C4 356E),
//         met grenzen, automatisch volgen na het schrijven en automatisch terugzetten na 10 minuten.
//
// Werkwijze (state machine in de hoofdlus; alle busverkeer via de bustaak):
//   1. "prepare": lees 41 <gebied> <adres> en toon de huidige waarde naast de nieuwe
//   2. de gebruiker bevestigt in de pagina ("confirm", met hetzelfde adres en dezelfde waarde)
//   3. stuur 42 <gebied> <adr hi> <adr lo> <hi> <lo> + CRC (vooraan in de wachtrij, voor de polling)
//   4. vergelijk de echo met het verstuurde frame
//   5. lees het adres terug: OK of AFWIJKING
//   6. (testadres) lees de waarde opnieuw na 1, 5, 15, 30, 60 en 120 s, met compressor, last, aanvoer en aanvoerdoel.
//      Staat onze waarde er na 10 minuten nog, dan zet Loribus de oude terug. "Terugzetten" kan ook met de hand.
//   Elke schrijfactie en elke volgmeting komt in /expert_writes.csv.
// Voorwaarden: juiste code, "Schrijven naar Loria toestaan" aan, Loria online, één actie tegelijk,
// niet schrijven als de nieuwe waarde gelijk is aan de oude (tenzij "toch schrijven").
#include "loribus.h"
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <time.h>

static const char *EXPERT_PIN = "1234";
static const char *LOG_PATH = "/expert_writes.csv";

enum class XSt : uint8_t { IDLE, READ_OLD, CONFIRM, WRITING, WAIT_BACK, READ_BACK, DONE, ERROR,
                           MON_WAIT, MON_READ, RST_WRITE, RST_WAIT, RST_READ };
static XSt st = XSt::IDLE;
static uint8_t xArea = 0x87;
static uint16_t xAddr = 0, xNew = 0;
static bool xNow = false;                    // waarde "nu": bij het bevestigen opnieuw uit de netwerktijd
static int32_t xOld = -1, xBack = -1;        // −1 = onbekend
static bool xForce = false, xEchoOk = false, xWritten = false;
static char xEcho[40] = "", xResult[16] = "", xMsg[160] = "";
static uint32_t xAt = 0;

// testen minimale draaitijd
static const uint16_t FOLLOW_S[] = {1, 5, 15, 30, 60, 120};
static const uint8_t NFOLLOW = sizeof FOLLOW_S / sizeof FOLLOW_S[0];
static const uint32_t RESTORE_S = 600;      // na 10 min: staat onze waarde er nog, dan terugzetten
struct Samp { uint16_t t; int32_t v; int8_t comp; float last, aanv, doel; };
static int8_t xKind = -1;                    // testKind(); −1 = geen test
static uint8_t xDemand = 0;                  // soort 2: gevraagde vraag (lage byte)
static Samp xSamp[NFOLLOW];
static uint8_t xNs = 0;                      // aantal genomen volgmetingen
static bool xOverwritten = false, xRstAuto = false;
static char xRst[48] = "";                   // uitkomst terugzetten
static uint32_t xWrAt = 0;                   // moment van schrijven (voor het volgen)

// resultaten uit de bustaak
static std::atomic<bool> cbDone{false};
static volatile bool cbOk = false;
static volatile uint8_t cbN = 0, cbExc = 0;
static uint8_t cbData[16];

static void onRead(uint32_t, bool ok, const uint8_t *d, uint8_t n, uint8_t exc) {
  cbOk = ok; cbExc = exc; cbN = min<uint8_t>(n, sizeof cbData);
  if (ok) memcpy(cbData, d, cbN);
  cbDone = true;
}
static void onWrite(uint32_t, bool ok, const uint8_t *d, uint8_t n, uint8_t exc) {   // d = ruw antwoord (echo)
  cbOk = ok; cbExc = exc; cbN = min<uint8_t>(n, sizeof cbData);
  if (n) memcpy(cbData, d, cbN);
  cbDone = true;
}

// adres: 4 hextekens (gebied 87) of 6 hextekens met gebied vooraan (87xxxx, C4xxxx, C6xxxx)
static bool parseAddr(String s, uint8_t &area, uint16_t &v) {
  s.trim(); s.replace(" ", ""); s.toUpperCase();
  if (s.startsWith("0X")) s = s.substring(2);
  if (s.isEmpty() || (s.length() > 4 && s.length() != 6)) return false;
  for (char c : s) if (!isxdigit((unsigned char) c)) return false;
  uint32_t x = strtoul(s.c_str(), nullptr, 16);
  area = s.length() == 6 ? (uint8_t) (x >> 16) : 0x87;
  v = (uint16_t) x;
  return true;
}

// klokwaarde uit de netwerktijd (lokale tijd): 7786 = uur·256 + minuut, 7779 = maand·256 + dag, 7776 = jaar
static bool clockNow(uint16_t a, uint16_t &v) {
  if (!historyTimeValid()) return false;
  time_t t = time(nullptr);
  struct tm tm; localtime_r(&t, &tm);
  v = a == 0x7786 ? (uint16_t) (tm.tm_hour << 8 | tm.tm_min)
    : a == 0x7779 ? (uint16_t) ((tm.tm_mon + 1) << 8 | tm.tm_mday)
    : (uint16_t) (tm.tm_year + 1900);
  return true;
}
// geldige klokwaarde? (beschermt tegen onzin in het klokgeheugen)
static bool clockValid(uint16_t a, uint16_t v) {
  uint8_t hi = v >> 8, lo = v & 0xFF;
  if (a == 0x7786) return hi <= 23 && lo <= 59;
  if (a == 0x7779) return hi >= 1 && hi <= 12 && lo >= 1 && lo <= 31;
  return v >= 2020 && v <= 2099;
}
// "UU:MM" (7786) of "DD-MM" (7779, dag eerst)
static bool parseClockText(uint16_t a, String s, uint16_t &v) {
  s.trim();
  int sep = a == 0x7786 ? s.indexOf(':') : a == 0x7779 ? s.indexOf('-') : -1;
  if (sep <= 0) return false;
  long x = s.substring(0, sep).toInt(), y = s.substring(sep + 1).toInt();
  if (a == 0x7786) v = (uint16_t) (x << 8 | y);
  else v = (uint16_t) (y << 8 | x);   // DD-MM → maand·256 + dag
  return x >= 0 && y >= 0 && x < 256 && y < 256;
}
// waarde: decimaal, of hex met 0x / $ / h aan het eind (of met A–F erin)
static bool parseValue(String s, uint16_t &v) {
  s.trim(); s.replace(" ", ""); s.toUpperCase();
  bool hex = false;
  if (s.startsWith("0X")) { s = s.substring(2); hex = true; }
  else if (s.startsWith("$")) { s = s.substring(1); hex = true; }
  else if (s.endsWith("H")) { s = s.substring(0, s.length() - 1); hex = true; }
  if (s.isEmpty()) return false;
  for (char c : s) { if (!isxdigit((unsigned char) c)) return false; if (!isdigit((unsigned char) c)) hex = true; }
  unsigned long x = strtoul(s.c_str(), nullptr, hex ? 16 : 10);
  if (x > 0xFFFF) return false;
  v = (uint16_t) x;
  return true;
}
// testwaarde. Soort 0/1 (temperatuur): "29,8" of "29.8" of "30" = °C; een geheel getal ≥ 100 = tienden (298).
// Soort 2 (vraag): 0–100. Grenzen: aanvoer 15–35 °C en onder par. 32; kamer 15–22 °C.
static bool parseTest(int kind, String s, uint16_t &v, String &err) {
  s.trim(); s.replace(',', '.');
  if (s.isEmpty()) { err = "Geef een waarde."; return false; }
  for (char c : s) if (!isdigit((unsigned char) c) && c != '.') { err = "Waarde: alleen cijfers (bijv. 29,8 of 298)."; return false; }
  float x = s.toFloat();
  if (kind == 2) {
    if (s.indexOf('.') >= 0 || x > 100) { err = "Vraag: geheel getal 0–100."; return false; }
    v = (uint16_t) x;
    return true;
  }
  int t = (s.indexOf('.') >= 0 || x < 100) ? (int) lroundf(x * 10) : (int) x;
  if (kind == 1) {
    if (t < 150 || t > 220) { err = "Kamersetpoint: 15,0–22,0 °C."; return false; }
  } else {
    if (t < 150 || t > 350) { err = "Aanvoer: 15,0–35,0 °C."; return false; }
    float mx = rv("max_aanvoer");
    if (!isnan(mx) && mx > 0 && t >= (int) lroundf(mx * 10)) { err = "Aanvoer moet onder par. 32 (max. aanvoer) blijven."; return false; }
  }
  v = (uint16_t) t;
  return true;
}

static void setErr(const char *m) { strlcpy(xMsg, m, sizeof xMsg); st = XSt::ERROR; }

// één regel in /expert_writes.csv; "nieuw" en "echo" alleen bij de schrijfactie zelf
static void logLine(int32_t newV, const char *echo, int32_t back, const char *result) {
  bool fresh = !LittleFS.exists(LOG_PATH);
  File f = LittleFS.open(LOG_PATH, "a");
  if (!f) return;
  if (fresh) f.print("tijd;adres;oud;nieuw;echo;terug;resultaat\n");
  char t[24] = "";
  time_t now = time(nullptr);
  if (now > 1700000000) { struct tm tm; localtime_r(&now, &tm); strftime(t, sizeof t, "%Y-%m-%d %H:%M:%S", &tm); }
  else snprintf(t, sizeof t, "uptime %lus", (unsigned long) (millis() / 1000));
  char old[12] = "", nw[12] = "", bk[12] = "";
  if (xOld >= 0) snprintf(old, sizeof old, "%ld", (long) xOld);
  if (newV >= 0) snprintf(nw, sizeof nw, "%ld", (long) newV);
  if (back >= 0) snprintf(bk, sizeof bk, "%ld", (long) back);
  f.printf("%s;%02X %04X;%s;%s;%s;%s;%s\n", t, xArea, xAddr, old, nw, echo, bk, result);
  f.close();
}

// is onze testwaarde nog aanwezig? (soort 2: alleen de lage byte, de hoge byte FCD1 laten we met rust)
static bool stillOurs(int32_t v) {
  if (v < 0) return false;
  return xKind == 2 ? (v & 0xFF) == (xNew & 0xFF) : v == (int32_t) xNew;
}

static bool startRestore(bool autoR, String &err) {
  if (xOld < 0) { err = "Oude waarde onbekend; terugzetten kan niet."; return false; }
  cbDone = false;
  if (!loriaWriteRam(xArea, xAddr, (uint16_t) xOld, onWrite, err)) return false;
  xRstAuto = autoR;
  st = XSt::RST_WRITE;
  xAt = millis();
  return true;
}

static bool testBusy() { return st == XSt::MON_WAIT || st == XSt::MON_READ || st == XSt::RST_WRITE || st == XSt::RST_WAIT || st == XSt::RST_READ; }

bool expertCmd(const String &action, const String &pin, const String &addr, const String &value, bool force, String &err) {
  if (pin != EXPERT_PIN) { err = "Onjuiste code."; return false; }
  if (action == "check") return true;
  if (action == "restore") {
    if (st == XSt::MON_WAIT || (st == XSt::DONE && xKind >= 0 && xWritten)) return startRestore(false, err);
    err = testBusy() ? "Even wachten: er loopt nog een meting." : "Er is geen test om terug te zetten.";
    return false;
  }
  if (testBusy()) { err = "Er loopt een test (volgen tot 10 min). Wacht, of druk op 'Terugzetten'."; return false; }
  if (action == "cancel") { if (st == XSt::CONFIRM || st == XSt::DONE || st == XSt::ERROR) st = XSt::IDLE; return true; }
  bool busy = st == XSt::READ_OLD || st == XSt::WRITING || st == XSt::WAIT_BACK || st == XSt::READ_BACK;
  if (busy) { err = "Er loopt al een actie; wacht tot die klaar is."; return false; }
  uint16_t a = 0, v = 0;
  uint8_t area = 0x87;
  if (!parseAddr(addr, area, a)) { err = "Adres: 4 hexadecimale tekens, bijv. 8247."; return false; }
  bool now = false;
  int kind = testKind(area, a);
  if (kind >= 0) {
    if (!parseTest(kind, value, v, err)) return false;
    float kn = rv("kanaal"), vs = rv("vraag_sww");
    if ((!isnan(kn) && (int) kn == 0x50) || der.sww || (!isnan(vs) && vs > 0)) { err = "Tapwater is actief: test alleen tijdens verwarmen."; return false; }
  } else if (area == 0xC4) {
    if (!clockAddrOk(a)) { err = "Gebied C4: alleen de klok (7786, 7779, 7776) en de test 356E."; return false; }
    String vs = value; vs.trim(); vs.toLowerCase();
    if (vs == "nu") {
      if (!clockNow(a, v)) { err = "De netwerktijd is nog niet bekend; 'nu' kan nog niet."; return false; }
      now = true;
    } else if (!parseClockText(a, value, v) && !parseValue(value, v)) {
      err = "Klokwaarde: 'nu', UU:MM (7786), DD-MM (7779), jaar (7776), of hex met 0x."; return false;
    }
    if (!clockValid(a, v)) { err = "Geen geldige klokwaarde (uur 0–23, minuut 0–59, maand 1–12, dag 1–31, jaar 2020–2099)."; return false; }
  } else if (area == 0xC6) {
    err = "Gebied C6: alleen de testen 150F (kamersetpoint) en 1504 (gewenste aanvoer)."; return false;
  } else if (area != 0x87) {
    err = "Gebied: alleen 87 (parameters), C4 (klok, test 356E) of C6 (testen)."; return false;
  } else {
    if (!expertAddrOk(a)) { err = "Adres buiten 8131–8300 (of werkgeheugen: programmablok F94A–FA20, pauzetimer F1E8, testen F275/F4B5/FCD0): geweigerd."; return false; }
    if (!parseValue(value, v)) { err = "Waarde: 0–65535 decimaal, of hex met 0x (bijv. 0x00C8)."; return false; }
  }
  if (!loriaOnline) { err = "Geen verbinding met de Loria."; return false; }
  if (action == "prepare") {
    xArea = area; xAddr = a; xNew = v; xNow = now; xForce = force; xOld = xBack = -1; xEchoOk = xWritten = false;
    xKind = (int8_t) kind; xDemand = kind == 2 ? (uint8_t) v : 0;
    xNs = 0; xOverwritten = false; xRst[0] = 0;
    xEcho[0] = xResult[0] = xMsg[0] = 0;
    cbDone = false;
    st = XSt::READ_OLD;
    xAt = millis();
    loriaReadOnce((uint32_t) area << 16 | a, onRead);
    return true;
  }
  if (action == "confirm") {
    // soort 2: xNew is na het lezen uit de oude hoge byte + de gevraagde vraag opgebouwd; vergelijk dan de vraag
    bool sameVal = kind == 2 ? (xKind == 2 && v == xDemand) : (!now && v == xNew);
    if (st != XSt::CONFIRM || area != xArea || a != xAddr || now != xNow || (!now && !sameVal)) { err = "Eerst 'Lees en vergelijk' voor dit adres en deze waarde."; return false; }
    if (now) xNew = v;                     // "nu": de tijd van dit moment, niet die van 'Lees en vergelijk'
    xForce = force;
    if (xOld == (int32_t) xNew && !xForce) { err = "De nieuwe waarde is gelijk aan de oude; niet geschreven. Kies 'toch schrijven' voor een test."; return false; }
    if (!writeEnabled) { err = "Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan."; return false; }
    cbDone = false;
    bool ok = (xArea == 0x87 && xKind < 0) ? loriaWrite87(xAddr, xNew, onWrite, err) : loriaWriteRam(xArea, xAddr, xNew, onWrite, err);
    if (!ok) return false;
    xWritten = true;
    st = XSt::WRITING;
    xAt = millis();
    return true;
  }
  err = "Onbekende actie.";
  return false;
}

// echo controleren: volledig frame terug, of het korte antwoord <adres> 42 02 <hi> <lo> CRC
static bool echoOk(uint16_t val) {
  uint8_t exp[9] = {cfg.loriaAddr, 0x42, xArea, (uint8_t) (xAddr >> 8), (uint8_t) xAddr, (uint8_t) (val >> 8), (uint8_t) val, 0, 0};
  uint16_t c = 0xFFFF;
  for (int i = 0; i < 7; i++) { c ^= exp[i]; for (int b = 0; b < 8; b++) c = (c & 1) ? (c >> 1) ^ 0xA001 : c >> 1; }
  exp[7] = c & 0xFF; exp[8] = c >> 8;
  if (cbN == 9 && !memcmp(exp, cbData, 9)) return true;
  if (cbN == 7 && cbData[0] == cfg.loriaAddr && cbData[1] == 0x42 && cbData[2] == 0x02 &&
      cbData[3] == (uint8_t) (val >> 8) && cbData[4] == (uint8_t) val) {
    uint16_t c7 = 0xFFFF;
    for (int i = 0; i < 5; i++) { c7 ^= cbData[i]; for (int b = 0; b < 8; b++) c7 = (c7 & 1) ? (c7 >> 1) ^ 0xA001 : c7 >> 1; }
    return cbData[5] == (c7 & 0xFF) && cbData[6] == (c7 >> 8);
  }
  return false;
}

void expertLoop() {
  uint32_t el = millis() - xAt;
  switch (st) {
    case XSt::READ_OLD:
      if (cbDone) {
        cbDone = false;
        if (!cbOk || cbN < 2) { setErr(cbExc ? "Lezen gaf een foutcode; adres niet leesbaar." : "Geen antwoord bij het lezen."); break; }
        xOld = cbData[0] << 8 | cbData[1];
        if (xKind == 2) xNew = (uint16_t) ((xOld & 0xFF00) | xDemand);       // hoge byte (FCD1) ongemoeid
        else if (xKind >= 0) {
          int16_t o = (int16_t) xOld;                                       // temperaturen: s16 ×10
          if (abs((int) xNew - (int) o) > 50) {
            snprintf(xMsg, sizeof xMsg, "Huidige waarde %.1f °C: de nieuwe mag hooguit 5 K verschillen. Geweigerd.", o / 10.0f);
            st = XSt::ERROR; break;
          }
        }
        st = XSt::CONFIRM;
        snprintf(xMsg, sizeof xMsg, xOld == xNew ? "Gelijk aan de huidige waarde." :
                 (xKind >= 0 && !der.comp) ? "Let op: de compressor staat uit. Controleer en bevestig." : "Controleer en bevestig.");
      } else if (el > 3000) setErr("Geen antwoord bij het lezen.");
      break;
    case XSt::WRITING:
      if (cbDone || el > 3000) {
        bool got = cbDone && cbN > 0;
        cbDone = false;
        xEchoOk = got && echoOk(xNew);
        if (got) strlcpy(xEcho, fmtHex(cbData, cbN).c_str(), sizeof xEcho); else strlcpy(xEcho, "geen", sizeof xEcho);
        xWrAt = millis();
        st = XSt::WAIT_BACK;
        xAt = millis();
      }
      break;
    case XSt::WAIT_BACK:
      if (el > 500) { cbDone = false; st = XSt::READ_BACK; xAt = millis(); loriaReadOnce((uint32_t) xArea << 16 | xAddr, onRead); }
      break;
    case XSt::READ_BACK:
      if (cbDone || el > 3000) {
        bool ok = cbDone && cbOk && cbN >= 2;
        cbDone = false;
        if (ok) xBack = cbData[0] << 8 | cbData[1];
        // F1E8 (pauzetimer) telt elke seconde af: tot 5 s lager telt als goed
        bool same = ok && (xBack == xNew || (xArea == 0x87 && xAddr == 0xF1E8 && xBack < (int32_t) xNew && (int32_t) xNew - xBack <= 5));
        // klok uur/minuut: de minuut kan tussen schrijven en teruglezen verspringen (+1, ook 23:59 → 00:00)
        if (ok && !same && xArea == 0xC4 && xAddr == 0x7786) {
          int m = (xNew >> 8) * 60 + (xNew & 0xFF), b = (xBack >> 8) * 60 + (xBack & 0xFF);
          same = (b - m + 1440) % 1440 == 1;
        }
        if (ok && !same && xKind == 2) same = stillOurs(xBack);
        strlcpy(xResult, same ? "OK" : "AFWIJKING", sizeof xResult);
        snprintf(xMsg, sizeof xMsg, ok ? (same ? "Teruggelezen waarde klopt." : "Teruggelezen waarde wijkt af.") : "Teruglezen mislukt.");
        logf(same ? 'I' : 'W', "expert", "%02X %04X: oud %ld, nieuw %u, echo %s, terug %ld → %s", xArea, xAddr, (long) xOld, xNew, xEcho, (long) xBack, xResult);
        logLine(xNew, xEcho, xBack, xResult);
        if (xArea == 0xC4 && xKind < 0) { loriaPollNow("klok"); loriaPollNow("maanddag"); loriaPollNow("jaar"); }   // klokcontrole direct bijwerken
        if (xKind >= 0) {
          if (ok && !same) xOverwritten = true;
          st = XSt::MON_WAIT;               // volgen
          strlcpy(xMsg, same ? "Geschreven. Volgen na 1, 5, 15, 30, 60 en 120 s; na 10 min terugzetten als de waarde er nog staat."
                             : "Direct al overschreven of niet overgenomen. Volgen loopt door tot 120 s.", sizeof xMsg);
        } else st = XSt::DONE;
      }
      break;
    case XSt::MON_WAIT: {
      uint32_t since = (millis() - xWrAt) / 1000;
      if (xNs < NFOLLOW && since >= FOLLOW_S[xNs]) { cbDone = false; st = XSt::MON_READ; xAt = millis(); loriaReadOnce((uint32_t) xArea << 16 | xAddr, onRead); }
      else if (xNs >= NFOLLOW) {
        if (xOverwritten) {
          strlcpy(xRst, "niet nodig (Loria overschreef)", sizeof xRst);
          strlcpy(xMsg, "Klaar: de Loria heeft de waarde zelf overschreven; niets terug te zetten.", sizeof xMsg);
          logLine(-1, "", -1, "volgen klaar: overschreven door de Loria");
          st = XSt::DONE;
        } else if (since >= RESTORE_S) { cbDone = false; st = XSt::MON_READ; xAt = millis(); loriaReadOnce((uint32_t) xArea << 16 | xAddr, onRead); }
      }
      break;
    }
    case XSt::MON_READ:
      if (cbDone || el > 3000) {
        bool ok = cbDone && cbOk && cbN >= 2;
        cbDone = false;
        int32_t v = ok ? (cbData[0] << 8 | cbData[1]) : -1;
        if (xNs < NFOLLOW) {
          Samp &s = xSamp[xNs];
          s.t = FOLLOW_S[xNs]; s.v = v; s.comp = der.comp ? 1 : 0;
          s.last = rv("compressor_last"); s.aanv = rv("aanvoer"); s.doel = rv("aanvoerdoel");
          if (ok && !stillOurs(v)) xOverwritten = true;
          char r[112];
          snprintf(r, sizeof r, "volg +%us: compressor %s, last %.0f %%, aanvoer %.1f, aanvoerdoel %.1f%s", s.t, s.comp ? "aan" : "uit",
                   s.last, s.aanv, s.doel, ok ? (stillOurs(v) ? ", waarde staat" : ", overschreven") : ", lezen mislukt");
          logLine(-1, "", v, r);
          xNs++;
          st = XSt::MON_WAIT;
        } else {                                       // controle na 10 min
          if (ok && stillOurs(v)) {
            String e;
            logLine(-1, "", v, "na 10 min staat de waarde er nog: automatisch terugzetten");
            if (!startRestore(true, e)) { snprintf(xMsg, sizeof xMsg, "Terugzetten lukte niet: %s", e.c_str()); strlcpy(xRst, "mislukt", sizeof xRst); st = XSt::DONE; }
          } else {
            strlcpy(xRst, ok ? "niet nodig (Loria overschreef)" : "controle mislukt", sizeof xRst);
            strlcpy(xMsg, ok ? "Klaar: na 10 min had de Loria de waarde zelf vervangen." : "Klaar, maar de controle na 10 min kon niet lezen.", sizeof xMsg);
            logLine(-1, "", v, ok ? "na 10 min overschreven door de Loria" : "controle na 10 min: lezen mislukt");
            st = XSt::DONE;
          }
        }
      }
      break;
    case XSt::RST_WRITE:
      if (cbDone || el > 3000) { cbDone = false; st = XSt::RST_WAIT; xAt = millis(); }
      break;
    case XSt::RST_WAIT:
      if (el > 500) { cbDone = false; st = XSt::RST_READ; xAt = millis(); loriaReadOnce((uint32_t) xArea << 16 | xAddr, onRead); }
      break;
    case XSt::RST_READ:
      if (cbDone || el > 3000) {
        bool ok = cbDone && cbOk && cbN >= 2;
        cbDone = false;
        int32_t v = ok ? (cbData[0] << 8 | cbData[1]) : -1;
        bool back = ok && (xKind == 2 ? (v & 0xFF) == (xOld & 0xFF) : v == xOld);
        snprintf(xRst, sizeof xRst, "%s: %s", xRstAuto ? "automatisch" : "met de hand", back ? "OK" : ok ? "wijkt af" : "teruglezen mislukt");
        snprintf(xMsg, sizeof xMsg, "Teruggezet (%s). Teruggelezen: %ld.", xRst, (long) v);
        logf(back ? 'I' : 'W', "expert", "%02X %04X teruggezet naar %ld (%s), terug %ld", xArea, xAddr, (long) xOld, xRstAuto ? "auto" : "hand", (long) v);
        logLine((int32_t) xOld, "", v, xRstAuto ? (back ? "terugzetten (auto) OK" : "terugzetten (auto) AFWIJKING") : (back ? "terugzetten (hand) OK" : "terugzetten (hand) AFWIJKING"));
        st = XSt::DONE;
      }
      break;
    default: break;
  }
}

void expertStatusJson(String &out) {
  static const char *names[] = {"idle", "read_old", "confirm", "writing", "wait_back", "read_back", "done", "error",
                                "mon_wait", "mon_read", "rst_write", "rst_wait", "rst_read"};
  JsonDocument d;
  d["state"] = names[(int) st];
  char b[8];
  snprintf(b, sizeof b, "%04X", xAddr); d["addr"] = b;
  snprintf(b, sizeof b, "%02X", xArea); d["area"] = b;
  d["now"] = xNow;
  d["new"] = xNew;
  if (xOld >= 0) d["old"] = xOld; else d["old"] = nullptr;
  if (xBack >= 0) d["back"] = xBack; else d["back"] = nullptr;
  d["echo"] = xEcho;
  d["echo_ok"] = xEchoOk;
  d["result"] = xResult;
  d["msg"] = xMsg;
  d["write_enabled"] = (bool) writeEnabled;
  d["min"] = "8131"; d["max"] = "8300";
  d["kind"] = xKind;
  if (xKind >= 0) {
    JsonArray f = d["follow"].to<JsonArray>();
    for (uint8_t i = 0; i < xNs; i++) {
      JsonObject o = f.add<JsonObject>();
      o["t"] = xSamp[i].t;
      if (xSamp[i].v >= 0) o["v"] = xSamp[i].v; else o["v"] = nullptr;
      o["comp"] = xSamp[i].comp;
      if (!isnan(xSamp[i].last)) o["last"] = xSamp[i].last;
      if (!isnan(xSamp[i].aanv)) o["aanv"] = xSamp[i].aanv;
      if (!isnan(xSamp[i].doel)) o["doel"] = xSamp[i].doel;
    }
    d["overwritten"] = xOverwritten;
    d["restore"] = xRst;
    if (st == XSt::MON_WAIT || st == XSt::MON_READ) {
      uint32_t since = (millis() - xWrAt) / 1000;
      d["since"] = since;
      d["restore_in"] = since < RESTORE_S ? RESTORE_S - since : 0;
    }
  }
  serializeJson(d, out);
}
