// Loria Duo – RS485-bus met de eigen Loria-functie 0x41 (lezen) en 0x42 (schrijven)
// Vraag:    [adres] 41 [c2 c1 c0] [CRC lo hi]
// Antwoord: [adres] 41 [n] [data x n] [CRC lo hi]      fout: [adres] C1 [code] [CRC]
#include "loribus.h"
#include <deque>
#include <mutex>
#include <driver/gpio.h>

// ------------------------------------------------------------------ registerlijst
// Bronnen: eigen display-vergelijking (nov 2026) en github.com/LacsapOV/Atlantic-Loria-Modbus
const Reg REGS[] = {
  // key               naam                                     code      decoder         eenheid elke zekerheid
  {"aanvoer",        "Aanvoertemperatuur",                    0xC4178F, Dec::S16_10,  "°C",    1, "Zeker (Info 3)"},
  {"retour",         "Retourtemperatuur",                     0xC417DA, Dec::S16_10,  "°C",    1, "Zeker (Info 5)"},
  {"tapwater",       "Tapwatertemperatuur",                   0xC43561, Dec::S16_10,  "°C",    1, "Zeker (Info 11)"},
  {"buiten",         "Buitentemperatuur",                     0xC66601, Dec::S16_10,  "°C",    1, "Zeker (Info 2)"},
  {"buiten_gem",     "Buitentemperatuur gemiddeld (ca. 8 uur)",0xC44D25, Dec::S16_10,  "°C",    4, "Sterk"},
  {"gewenste_aanvoer","Gewenste aanvoertemperatuur",          0xC61504, Dec::S16_10,  "°C",    1, "Zeker (Info 4)"},
  {"debiet",         "Debiet",                                0xC474B9, Dec::U16_10,  "L/min", 1, "Zeker (Info 6)"},
  {"aanvoerdoel",    "Actief aanvoerdoel",                    0xC4356E, Dec::S16_10,  "°C",    1, "Zeker (kopie Info 4)"},
  {"fase",           "Bedrijfsfase (code)",                   0xC40FC2, Dec::U16,     "",      1, "Waargenomen"},
  {"compressor_stap","Compressor aan/uit (3 = aan)",          0xC430FD, Dec::BYTE0,   "",      1, "Sterk"},
  {"compressorstarts","Compressorstarts (teller Loria)",      0xC6039B, Dec::U16,     "",      1, "Sterk"},
  {"compressor_last", "Compressorlast (81 77 4A = RAM F4D5)",  0x81774A, Dec::U16,     "%",     1, "Bevestigd 29 nov (357/357)"},
  {"vraag_cv",       "Warmtevermogen CV ruw (RAM FCD0, × 36 W)",0x87FCD0, Dec::LO,    "",      1, "Bevestigd 11 dec (= C67229); 0 bij ontdooien/tapwater; sleutel blijft vraag_cv"},
  {"vraag_sww",      "Warmtevermogen tapwater ruw (RAM FCD4, × 36 W)",0x87FCD4, Dec::LO,  "",      1, "Bevestigd 11 dec (= C6728C); > 0 tijdens tapwater; sleutel blijft vraag_sww"},
  {"kanaal",         "Actief kanaal (RAM F68D: 32 = CV, 80 = tapwater)",0x87F68C, Dec::HI, "",  1, "Volglijsten 3-4 dec (1.14.1; was F4B6, onjuist)"},
  {"pauze_par36",    "Restduur verwarmingsstop par. 36 (RAM F1E8)",0x87F1E8, Dec::U16, "s",     1, "Bevestigd 4 dec (5 u = 18000 s)"},
  {"par36",          "Par. 36 versneld verlagen (8292)",      0x878292, Dec::LO_10,   "°C/h", 40, "Bevestigd 4-5 dec (×0,1; 1,0 = 10)"},
  {"warmte_cv_kw",   "Warmteafgifte CV (Loria)",              0xC67229, Dec::U16_36W, "kW",    1, "Bevestigd 11 dec: × 36 W (= FCD0; integraal = dagteller FCDC)"},
  {"warmte_sww_kw",  "Warmteafgifte tapwater (Loria)",        0xC6728C, Dec::U16_36W, "kW",    1, "Bevestigd 11 dec: × 36 W (= FCD4; integraal = dagteller FCE4)"},
  {"koudemiddel",    "Koudemiddel plaatwisselaar",            0xC4748A, Dec::S16_10,  "°C",    1, "Sterk"},
  {"bijverwarming",  "Elektrische bijverwarming (83 = aan)",  0xC672D6, Dec::U16,     "",      1, "Sterk"},
  {"bijverw_hele",   "Bijverwarming vandaag (hele 0,1 kWh)",  0xC672E5, Dec::U16,     "",      2, "Sterk"},
  {"bijverw_frac",   "Bijverwarming vandaag (honderdsten)",   0xC672D9, Dec::U16,     "",      2, "Sterk"},
  {"warmte_cv_dag",  "Warmte CV vandaag (Loria)",             0xC6724F, Dec::U16_10,  "kWh",   2, "Sterk"},
  {"warmte_sww_dag", "Warmte tapwater vandaag (Loria)",       0xC672BF, Dec::U16_10,  "kWh",   2, "Sterk"},
  {"buitenunit",     "Buitenunit luchttemperatuur",           0xC474B6, Dec::S16_10,  "°C",    2, "Gecorreleerd 6004"},
  {"gewenste_kamer", "Gewenste kamertemperatuur",             0xC6150F, Dec::S16_10,  "°C",    4, "Bevestigd"},
  {"gemeten_kamer",  "Gemeten kamertemperatuur",              0xC61511, Dec::S16_10,  "°C",    4, "Alleen met kamervoeler"},
  {"sww_setpoint",   "Tapwater-setpoint (actief)",            0xC174EC, Dec::U16_10,  "°C",    4, "Bevestigd 6004 en 6008"},
  {"boost",          "Boost tapwater (par. 95)",              0xC37449, Dec::U16,     "",      4, "Bevestigd"},
  {"noodbedrijf",    "Noodbedrijf (par. 97)",                 0xC33F64, Dec::U16,     "",      4, "Sterk"},
  {"pompsnelheid",   "Circulatiepomp snelheid",               0xC41426, Dec::BYTE0,   "%",     4, "Getest 6004 (par. 70)"},
  {"klok",           "Klok Loria",                            0xC47786, Dec::CLOCK,   "",      4, "Zeker (Info 1)"},
  {"jaar",           "Datum Loria: jaar",                     0xC47776, Dec::U16,     "",     40, "Bevestigd"},
  {"maanddag",       "Datum Loria: maand en dag",             0xC47779, Dec::MD,      "",     40, "Bevestigd"},
  {"weekdag",        "Weekdag Loria (1 = maandag)",           0xC4782C, Dec::U16,     "",     40, "Bevestigd"},
  {"par32",          "Max. aanvoertemperatuur (par. 32)",     0x051236, Dec::BYTE0,   "°C",   40, "Getest 6008"},
  // parametertabel 87 8131–8300 (schrijfadressen, getest 28 nov 2026); elke ~10 min en direct na schrijven
  {"modus_cv",       "Bedrijfsstand verwarming (8241)",       0x878241, Dec::LO,      "",     40, "Bevestigd 28 nov"},
  {"modus_tapwater", "Bedrijfsstand tapwater (8243)",         0x878243, Dec::LO,      "",     40, "Bevestigd 28 nov"},
  {"kamer_comfort",  "Kamersetpoint comfort (8247)",          0x878247, Dec::U16_10,  "°C",   40, "Bevestigd"},
  {"kamer_eco",      "Kamersetpoint eco (824B)",              0x87824B, Dec::U16_10,  "°C",   40, "Bevestigd 29 nov"},
  {"sww_comfort",    "Tapwater comfort (817A)",               0x878179, Dec::HI,      "°C",   40, "Bevestigd 23/28 nov"},
  {"sww_eco",        "Tapwater eco (8264)",                   0x878263, Dec::HI,      "°C",   40, "Bevestigd 23/28 nov"},
  {"stooklijn_helling","Stooklijn helling (par. 30, 825B)",   0x87825B, Dec::LO_10,   "",     40, "Bevestigd 23 nov"},
  {"stooklijn_verschuiving","Stooklijn verschuiving (par. 31, 825C)",0x87825B, Dec::HI_S8_10,"K",40, "Bevestigd 28 nov"},
  {"max_aanvoer",    "Max. aanvoer (par. 32, 81AF)",          0x8781AF, Dec::LO,      "°C",   40, "Bevestigd 28 nov"},
  {"ruimtevoeler",   "Invloed ruimtevoeler (par. 33, 8265)",  0x878265, Dec::LO,      "%",    40, "Bevestigd 28 nov"},
  {"pompstand",      "Pompstand (par. 70, 81B7)",             0x8781B7, Dec::LO_HN,   "",     40, "Bevestigd 28 nov"},
  {"loria_firmware", "Firmwareversie Loria (par. 9, C2 0098)", 0xC20098, Dec::U16_100, "",    255, "Bevestigd 12 dec (0A AD = 27.33)"},
  // installateursparameters (1.18; gevonden 11 dec met dumps van de parametertabel voor en na een wijziging op het display)
  {"par7",           "Par. 7 verbod el. element CV (8223 bit 2)",   0x878223, Dec::LO_B2, "",   40, "Bevestigd 11 dec (1 = verbod)"},
  {"par8",           "Par. 8 verbod el. element tapwater (8223 bit 1)",0x878223, Dec::LO_B1, "", 40, "Bevestigd 11 dec (1 = verbod)"},
  {"par71",          "Par. 71 automatische omschakeling stand-by (81E7)",0x8781E7, Dec::LO, "",  40, "Bevestigd 11 dec (1 = automatisch, 0 = handmatig)"},
  {"par72",          "Par. 72 buitentemp. omschakeling stand-by (81E8)",0x8781E7, Dec::HI, "°C", 40, "11 dec: 0x10 = 16 °C (display), hoge byte van 81E7"},
  {"par73",          "Par. 73 antilegionella (8185)",          0x878185, Dec::LO_NZ,   "",     40, "Bevestigd 11 dec (FF = aan, 00 = uit)"},
  {"par79",          "Par. 79 compressorverbod bij ontlasting (8163 bit 1)",0x878163, Dec::LO_B1, "", 40, "Bevestigd 11 dec (1 = verbod)"},
  // 1.18.11: achteraan toegevoegd, zodat de volgorde (indexen) van de bestaande registers gelijk blijft
  {"element_tapwater", "Element tapwater 1,6 kW aan (RAM F68A, ≠ 0 = aan)", 0x87F68A, Dec::LO_NZ, "", 1, "Bevestigd 18 dec: 01 bij antilegionella (1,6 kW in C6 72BF); FF in testmodus par. 96"},
  {"klepstand",      "Driewegklep (RAM F622: 1 = verwarming, 2 = vat)", 0x87F622, Dec::LO, "",  1, "Sterk 12 dec (par. 96 test 4 + scan 6-7 dec); test 3 open (1.18.11)"},
  // 1.18.15: actieve foutcode van het display (Erxx), 0 = geen storing
  {"storing_code",   "Storingscode display (RAM FCF5, Erxx)", 0x87FCF4, Dec::HI, "",    1, "Sterk 14 dec: 0 in 37 dumps, 19 bij testmodus (3 dumps), 76 bij Er76"},
};
const size_t NREGS = sizeof(REGS) / sizeof(REGS[0]);
RegVal regVals[sizeof(REGS) / sizeof(REGS[0])];
std::vector<WatchVal> watchVals;
BusStats busStats = {};
volatile bool loriaOnline = false;
uint32_t loriaOfflineSince = 1;
volatile bool writeEnabled = false;
uint32_t writeEnabledAt = 0;
std::atomic<uint32_t> roundsDone{0};
static std::mutex qMutex;   // wachtrij wordt ook vanuit de web- en MQTT-taak gevuld

static constexpr uint32_t RESP_TIMEOUT_MS = 300;
static constexpr uint32_t GAP_MS = 40;
static constexpr uint32_t WRITE_AUTO_OFF_MS = 15UL * 60 * 1000;

enum class JobT : uint8_t { POLL, WATCH, ONCE, ROUND_END, XWRITE };
struct Job {
  JobT t;
  uint16_t idx;
  uint32_t code;
  uint8_t frame[10];
  uint8_t len;
  void (*cb)(uint32_t, bool, const uint8_t *, uint8_t, uint8_t);
};
static std::deque<Job> q;
static bool busy = false;
static Job cur;
static uint8_t rx[64];
static uint8_t rxn = 0;
static uint32_t sentAt = 0, lastByteAt = 0, lastDoneAt = 0, lastRoundAt = 0;
static uint32_t roundNo = 0;
static uint8_t consecutiveTimeouts = 0;
// terugleescontrole na een handmatige kamersetpoint-schrijfactie (webpagina of MQTT)

static uint16_t crc16(const uint8_t *d, size_t n) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < n; i++) {
    crc ^= d[i];
    for (int b = 0; b < 8; b++) crc = (crc & 1) ? (crc >> 1) ^ 0xA001 : crc >> 1;
  }
  return crc;
}

static void buildRead(Job &j, uint32_t code) {
  j.frame[0] = cfg.loriaAddr;
  j.frame[1] = 0x41;
  j.frame[2] = (code >> 16) & 0xFF;
  j.frame[3] = (code >> 8) & 0xFF;
  j.frame[4] = code & 0xFF;
  uint16_t c = crc16(j.frame, 5);
  j.frame[5] = c & 0xFF;
  j.frame[6] = c >> 8;
  j.len = 7;
  j.code = code;
}

int regIndex(const char *key) {
  for (size_t i = 0; i < NREGS; i++) if (!strcmp(REGS[i].key, key)) return (int) i;
  return -1;
}

float rv(const char *key) {
  int i = regIndex(key);
  if (i < 0) return NAN;
  // waarde ouder dan 5 rondes geldt als onbekend
  // okAt wordt door de bustaak (andere kern) gezet: met teken rekenen, een net nieuwere okAt is gewoon vers
  uint32_t okAt = regVals[i].okAt;
  if (!okAt || (int32_t) (millis() - okAt) > (int32_t) (cfg.pollSeconds * 1000UL * (REGS[i].every * 5 + 1))) return NAN;
  return regVals[i].v;
}

static float decode(Dec dec, const uint8_t *d, uint8_t n) {
  switch (dec) {
    case Dec::S16_10:   // 0x7FFF = geen voeler aangesloten
      return n >= 2 ? (((d[0] << 8) | d[1]) == 0x7FFF ? NAN : (int16_t) ((d[0] << 8) | d[1]) / 10.0f) : NAN;
    case Dec::U16_36W:  return n >= 2 ? (uint16_t) ((d[0] << 8) | d[1]) * 0.036f : NAN;   // kW (tot 1.17: ÷ 26,8 resp. ÷ 27,5)
    case Dec::MD:       return n >= 2 ? d[0] * 100.0f + d[1] : NAN;                      // 1121 = 21 nov
    case Dec::U16_10: return n >= 2 ? (uint16_t) ((d[0] << 8) | d[1]) / 10.0f : NAN;
    case Dec::U16:    return n >= 2 ? (float) ((d[0] << 8) | d[1]) : (n == 1 ? d[0] : NAN);
    case Dec::BYTE0:  return n >= 1 ? (float) d[0] : NAN;
    case Dec::CLOCK:  return n >= 2 ? d[0] * 100.0f + d[1] : NAN;   // 1931 = 19:31
    case Dec::LO:       return n >= 2 ? (float) d[1] : NAN;
    case Dec::HI:       return n >= 2 ? (float) d[0] : NAN;
    case Dec::LO_10:    return n >= 2 ? d[1] / 10.0f : NAN;
    case Dec::HI_S8_10: return n >= 2 ? (int8_t) d[0] / 10.0f : NAN;
    case Dec::LO_HN:    return n >= 2 ? (float) (d[1] >> 4) : NAN;
    case Dec::LO_B1:    return n >= 2 ? (float) ((d[1] >> 1) & 1) : NAN;
    case Dec::LO_B2:    return n >= 2 ? (float) ((d[1] >> 2) & 1) : NAN;
    case Dec::LO_NZ:    return n >= 2 ? (d[1] ? 1.0f : 0.0f) : NAN;
    case Dec::U16_100:  return n >= 2 ? (uint16_t) ((d[0] << 8) | d[1]) / 100.0f : NAN;
  }
  return NAN;
}

void loriaBegin() {
  pinMode(PIN_RS485_DE, OUTPUT);
  digitalWrite(PIN_RS485_DE, LOW);
  Serial1.setRxBufferSize(256);
  Serial1.begin(19200, SERIAL_8N1, PIN_RS485_RX, PIN_RS485_TX);
  gpio_pullup_en((gpio_num_t) PIN_RS485_RX);   // RX zweeft tijdens zenden
  watchVals.assign(cfg.watch.size(), WatchVal{});
  xTaskCreatePinnedToCore([](void *) {
    for (;;) { loriaLoop(); vTaskDelay(1); }
  }, "loria", 6144, nullptr, 3, nullptr, 1);
  logf('I', "loria", "RS485 19200 8N1, adres %u, elke %u s, %u registers", cfg.loriaAddr, cfg.pollSeconds, (unsigned) NREGS);
}

static void queueRound() {
  std::lock_guard<std::mutex> lk(qMutex);
  for (size_t i = 0; i < NREGS; i++) {
    if (roundNo % REGS[i].every) continue;
    Job j{};
    j.t = JobT::POLL;
    j.idx = i;
    buildRead(j, REGS[i].code);
    q.push_back(j);
  }
  if (watchVals.size() != cfg.watch.size()) watchVals.assign(cfg.watch.size(), WatchVal{});
  for (size_t i = 0; i < cfg.watch.size(); i++) {
    Job j{};
    j.t = JobT::WATCH;
    j.idx = i;
    buildRead(j, cfg.watch[i]);
    q.push_back(j);
  }
  Job e{};
  e.t = JobT::ROUND_END;
  q.push_back(e);
  roundNo++;
}

static void send(const Job &j) {
  while (Serial1.available()) Serial1.read();
  digitalWrite(PIN_RS485_DE, HIGH);
  delayMicroseconds(50);
  Serial1.write(j.frame, j.len);
  Serial1.flush();                       // wacht tot de laatste bit verstuurd is
  delayMicroseconds(20);
  digitalWrite(PIN_RS485_DE, LOW);
  rxn = 0;
  sentAt = lastByteAt = millis();
  busStats.req++;
}

// 0 = nog bezig, 1 = compleet, -1 = CRC-fout
static int frameComplete() {
  if (rxn < 3) return 0;
  uint8_t need;
  if (rx[1] == 0x41) need = 3 + rx[2] + 2;
  else if (rx[1] & 0x80) need = 5;
  else need = 0;   // onbekend (bijv. antwoord op 0x42): klaar na stilte
  if (need == 0 || need > sizeof(rx)) return 0;
  if (rxn < need) return 0;
  uint16_t c = crc16(rx, need - 2);
  return (rx[need - 2] == (c & 0xFF) && rx[need - 1] == (c >> 8)) ? 1 : -1;
}

static void finish(bool ok, int status) {
  // status: 1 ok, 0 timeout, -1 crc, 2 exceptie
  const uint8_t *d = rx + 3;
  uint8_t n = (status == 1 && rx[1] == 0x41) ? rx[2] : 0;
  uint8_t exc = (status == 2) ? rx[2] : 0;
  if (status == 1) { busStats.ok++; consecutiveTimeouts = 0; }
  else if (status == 0) { busStats.timeout++; consecutiveTimeouts++; }
  else if (status == -1) busStats.crc++;
  else if (status == 2) { busStats.exc++; consecutiveTimeouts = 0; }

  if (status == 1 || status == 2) {
    if (!loriaOnline) { loriaOnline = true; loriaOfflineSince = 0; logf('I', "loria", "Loria online"); }
  } else if (consecutiveTimeouts >= 3 && loriaOnline) {
    loriaOnline = false;
    loriaOfflineSince = millis();
    logf('W', "loria", "Loria offline: geen antwoord (A/B, adres, tweede master op de bus?)");
  }

  switch (cur.t) {
    case JobT::POLL: {
      RegVal &r = regVals[cur.idx];
      if (status == 1) {
        r.len = min<uint8_t>(n, 4);
        memcpy(r.raw, d, r.len);
        r.v = decode(REGS[cur.idx].dec, d, n);
        r.okAt = millis();
        r.ok++;
      } else {
        r.fail++;
        if (status == 2 && r.fail == 1) logf('W', "loria", "Register %06lX (%s): fout %u", (unsigned long) cur.code, REGS[cur.idx].key, exc);
      }
      break;
    }
    case JobT::WATCH:
      if (cur.idx < watchVals.size()) {
        WatchVal &w = watchVals[cur.idx];
        w.err = status != 1;
        w.exc = exc;
        if (status == 1) { w.len = min<uint8_t>(n, 8); memcpy(w.raw, d, w.len); w.okAt = millis(); }
      }
      break;
    case JobT::ONCE:
      if (cur.cb) cur.cb(cur.code, status == 1, d, n, exc);
      break;
    case JobT::XWRITE:                   // expert-schrijven: ruw antwoord (echo) doorgeven
      if (cur.cb) cur.cb(cur.code, rxn > 0 && status != -1, rx, rxn, exc);
      break;
    default: break;
  }
  busy = false;
  lastDoneAt = millis();
}

void loriaLoop() {
  uint32_t now = millis();
  if (writeEnabled && now - writeEnabledAt > WRITE_AUTO_OFF_MS) {
    setWriteEnabled(false);
    logf('I', "loria", "Schrijven automatisch uitgezet na 15 minuten");
  }
  if (!busy) {
    if (otaActive) return;               // firmware-upload: geen nieuwe vragen aan de Loria
    if (now - lastRoundAt >= (uint32_t) cfg.pollSeconds * 1000UL || lastRoundAt == 0) {
      bool pending = false;
      {
        std::lock_guard<std::mutex> lk(qMutex);
        for (auto &j : q) if (j.t == JobT::POLL || j.t == JobT::ROUND_END) { pending = true; break; }
      }
      if (!pending) { queueRound(); lastRoundAt = now ? now : 1; ledRoundBlue(); }
    }
    if (now - lastDoneAt < GAP_MS) return;
    {
      std::lock_guard<std::mutex> lk(qMutex);
      if (q.empty()) return;
      cur = q.front();
      q.pop_front();
    }
    if (cur.t == JobT::ROUND_END) {
      busStats.rounds++;
      roundsDone++;
      return;
    }
    send(cur);
    busy = true;
    return;
  }
  while (Serial1.available() && rxn < sizeof(rx)) {
    rx[rxn++] = Serial1.read();
    lastByteAt = millis();
  }
  if (rxn && rx[0] != cfg.loriaAddr) {   // rommel: weggooien
    rxn = 0;
  }
  int st = frameComplete();
  if (st == 1) { finish(true, (rx[1] & 0x80) ? 2 : 1); return; }
  if (st == -1) { finish(false, -1); return; }
  now = millis();
  if (cur.t == JobT::XWRITE && rxn && now - lastByteAt > 30) { finish(true, 3); return; }
  if (now - sentAt > RESP_TIMEOUT_MS) finish(false, 0);
}

void loriaPollNow(const char *key) {
  int i = regIndex(key);
  if (i < 0) return;
  Job j{};
  j.t = JobT::POLL;
  j.idx = i;
  buildRead(j, REGS[i].code);
  std::lock_guard<std::mutex> lk(qMutex);
  q.push_front(j);
}

void loriaReadOnce(uint32_t code, void (*cb)(uint32_t, bool, const uint8_t *, uint8_t, uint8_t)) {
  Job j{};
  j.t = JobT::ONCE;
  j.cb = cb;
  buildRead(j, code & 0xFFFFFF);
  std::lock_guard<std::mutex> lk(qMutex);
  q.push_front(j);
}

void setWriteEnabled(bool on) {
  writeEnabled = on;
  writeEnabledAt = millis();
  logf(on ? 'W' : 'I', "loria", "Schrijven naar Loria %s", on ? "TOEGESTAAN (gaat na 15 min vanzelf uit)" : "uit");
}

// Schrijfframe 42 <gebied> <adr hi> <adr lo> <waarde hi> <waarde lo> + CRC vooraan in de wachtrij (voor de polling).
static void queueXWrite(uint8_t area, uint16_t addr, uint16_t value, void (*cb)(uint32_t, bool, const uint8_t *, uint8_t, uint8_t), Job &j) {
  j = Job{};
  j.t = JobT::XWRITE;
  j.cb = cb;
  j.code = (uint32_t) area << 16 | addr;
  j.frame[0] = cfg.loriaAddr;
  j.frame[1] = 0x42;
  j.frame[2] = area; j.frame[3] = addr >> 8; j.frame[4] = addr & 0xFF;
  j.frame[5] = value >> 8; j.frame[6] = value & 0xFF;
  uint16_t cr = crc16(j.frame, 7);
  j.frame[7] = cr & 0xFF; j.frame[8] = cr >> 8;
  j.len = 9;
  std::lock_guard<std::mutex> lk(qMutex);
  q.push_front(j);
}

// Expert-schrijven: 42 87 <adr hi> <adr lo> <waarde hi> <waarde lo> + CRC.
// Alleen 87 8131–8300; de controle staat hier nog een keer, los van de webpagina en expert.cpp.
// Gaat vooraan in de wachtrij (voor de polling); er loopt er maar één tegelijk (bewaakt in expert.cpp).
bool loriaWrite87(uint16_t addr, uint16_t value, void (*cb)(uint32_t, bool, const uint8_t *, uint8_t, uint8_t), String &err, bool rem, bool force) {
  if (!expertAddrOk(addr)) { err = "Adres buiten 8131–8300 (of werkgeheugen: programmablok F94A–FA20 en pauzetimer F1E8): geweigerd."; return false; }
  bool ram = expertRamTest(addr);   // werkgeheugen: geen EEPROM-slijtage, dus geen dagteller/rem
  if (!writeEnabled && !force) { err = "Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan."; return false; }
  if (!loriaOnline) { err = "Geen verbinding met de Loria."; return false; }
  if (!ram && !wrCheck(addr, rem, 0, err)) return false;
  Job j;
  queueXWrite(0x87, addr, value, cb, j);
  if (ram) { logf('I', "loria", "Werkgeheugen 87 %04X = 0x%04X (geen EEPROM)", addr, value); return true; }
  wrCountEx(addr, rem);
  logf('W', "expert", "Schrijven 87 %04X = %u (0x%04X): %s (nog %d schrijfacties vandaag op deze pagina)", addr, value, value, fmtHex(j.frame, j.len).c_str(), wrLeft(addr));
  return true;
}

// Werkgeheugen buiten de parametertabel: de klok (C4 7786/7779/7776, volgens LacsapOV beschrijfbaar; 1.16.1) en de
// testadressen voor een minimale draaitijd (1.16.2: 87 F275/F4B5/FCD0, C6 150F/1504, C4 356E). Alleen werkgeheugen, dus
// geen EEPROM-dagteller. De grenzen per waarde bewaakt expert.cpp; hier alleen de adreslijst.
bool loriaWriteRam(uint8_t area, uint16_t addr, uint16_t value, void (*cb)(uint32_t, bool, const uint8_t *, uint8_t, uint8_t), String &err) {
  if (!ramWriteOk(area, addr)) { err = "Dit werkgeheugenadres is niet vrijgegeven."; return false; }
  if (!writeEnabled) { err = "Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan."; return false; }
  if (!loriaOnline) { err = "Geen verbinding met de Loria."; return false; }
  Job j;
  queueXWrite(area, addr, value, cb, j);
  logf('W', "expert", "Werkgeheugen %02X %04X = %u (0x%04X): %s", area, addr, value, value, fmtHex(j.frame, j.len).c_str());
  return true;
}
