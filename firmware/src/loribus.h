// Loribus firmware – gedeelde definities
#pragma once
#include <Arduino.h>
#include <vector>
#include <atomic>
#include <ArduinoJson.h>

#define LORIBUS_VERSION "1.18.20"

// ---------------------------------------------------------------- pinnen (print V24b)
constexpr int PIN_RS485_TX = 47;
constexpr int PIN_RS485_RX = 18;
constexpr int PIN_RS485_DE = 21;   // hoog = zenden
constexpr int PIN_LED_BLAUW = 40;
constexpr int PIN_LED_ROOD = 41;
constexpr int PIN_VBUS = 2;        // deler 220k / 47k
constexpr int PIN_BOOT = 0;

// ---------------------------------------------------------------- instellingen
struct Config {
  String wifiSsid, wifiPass;
  String hostname = "loribus";
  String apPass = "loribus123";
  bool mqttEnabled = false;
  String mqttHost;
  uint16_t mqttPort = 1883;
  String mqttUser, mqttPass;
  String mqttPrefix = "loribus";
  bool copEnabled = false;                                     // COP berekenen met stroomverbruik via MQTT
  float copEstFactor = 0.45f;                                  // geschatte COP = factor × Carnot (1.18)
  bool anomOn = true;                                          // afwijkingsdetectie (1.18.19)
  bool legAuto = true;                                         // par. 8 tijdelijk vrijgeven voor de antilegionellacyclus (1.18.5)
  String elecTopic = "loribus/invoer/elektrisch_vermogen";   // vermogen van de warmtepomp, extern via MQTT (kWh-meter, smart-home-systeem)
  bool elecKw = false;                                         // vermogen-topic in kW i.p.v. W
  String energyTopic;                                          // optioneel: tellerstand kWh (tussenmeter warmtepomp)
  bool discovery = false;                                      // Home Assistant / openHAB / Domoticz
  String discoveryPrefix = "homeassistant";
  uint8_t loriaAddr = 1;
  uint16_t pollSeconds = 15;
  bool leds = true;
  bool ledNight = false;                                       // nachtstand
  uint16_t ledNightFrom = 23 * 60, ledNightTo = 7 * 60;        // minuten na middernacht
  String webUser, webPass;                                     // leeg = geen wachtwoord
  String tz = "CET-1CEST,M3.5.0,M10.5.0/3";
  String ntp = "pool.ntp.org";
  std::vector<uint32_t> watch;                                 // extra registercodes (24 bit) voor onderzoek
  String watchFmt = "{}";                                      // weergave per volglijstcode (JSON, alleen voor de webpagina)
  // schrijfbewaking (geldt voor alle schrijfacties naar de Loria)
  uint16_t wrPageMax = 10;                                     // max. schrijfacties per EEPROM-pagina (32 bytes) per dag
  bool extControl = false;
  bool bsLegacyWasOn = false;                                  // blokstook stond aan in een oudere versie: één keer basissetpoint terugzetten
  uint16_t wrRemMin = 15;                                      // min. minuten tussen twee handmatige schrijfacties op hetzelfde adres (0 = uit)
  // meldingen (0 = uit)
  uint16_t alOfflineMin = 10;                                  // Loria langer offline dan .. min
  float alDhwMin = 38.0f;                                      // tapwater onder .. °C (30 min lang)
  uint16_t alStartsMax = 30;                                   // compressorstarts per dag
  uint16_t alDefrostMax = 15;                                  // ontdooicycli per dag
  uint16_t alClockMin = 2;                                     // melding als de Loria-klok meer minuten afwijkt (0 = uit)
  float alSupplyMax = 58.0f;                                   // vervallen in 1.15 (vervangen door de twee grenzen hieronder)
  float alSupCvMargin = 5.0f;                                  // CV: aanvoer boven par. 32 + .. K (0 = uit)
  float alSupDhw = 65.0f;                                      // tapwater: aanvoer boven .. °C (0 = uit)
  // pauzes via de par. 36-timer (RAM F1E8, geen EEPROM-slijtage); par. 36 moet > 0 staan
  bool pzAuto = false;                                         // pendelrem: na een korte run de uit-tijd verlengen
  uint8_t pzMode = 1;                                          // 0 = vast (pz_off), 1 = lerend (per band buitentemp., pzlearn.h)
  uint16_t pzMinRun = 30;                                      // doel minimale runtijd (min); korter = pendelen
  uint16_t pzOff = 20;                                         // uit-tijd na een korte run (vast), startwaarde per band (lerend)
  uint16_t pzMax = 60;                                         // langste automatische pauze (min)
  uint16_t pzDayMax = 360;                                     // automatische pauzes samen per dag (min)
  float pzTMin = 2.0f;                                         // geen pauze als het buiten kouder is (°C)
  bool pzPrice = false;                                        // dure uren (invoer/prijzen): na elke CV-stop langer uit
  uint16_t pzPriceOff = 45;                                    // gewenste uit-tijd in dure uren (min)
  bool pzSun = false;                                          // bij teruglevering geen pauze, en een eigen pauze afbreken
  uint16_t pzSunW = 800;                                       // teruglevering vanaf .. W
  // vervallen blokstook/zonneboost/dynamisch tarief (via het kamersetpoint, te veel EEPROM-schrijfacties):
  // alleen nog het basissetpoint om één keer terug te zetten als het in een oude versie aan stond
  float bsBase = 20.0f;
  float pzRoomMin = 19.5f;                                     // geen pauze als de koudste kamer (invoer/kamertemp_min) kouder is
};
extern Config cfg;
bool configLoad();
bool configSave();
void configToJson(String &out, bool withSecrets);
bool configFromJson(const String &json, String &err);
void configFactoryReset();

// ---------------------------------------------------------------- logboek
void logf(char lvl, const char *tag, const char *fmt, ...) __attribute__((format(printf, 3, 4)));
void logInit();
String logDump();                 // alle bewaarde regels
extern void (*logHook)(const char *line);

// ---------------------------------------------------------------- Loria-bus (eigen taak)
// LO/HI: lage/hoge byte van een 87-woord (antwoord = [adres+1, adres]); LO_10 = lage byte / 10; HI_S8_10 = hoge byte met teken / 10;
// LO_HN = hoge nibble van de lage byte (pompstand 81B7)
// U16_36W = woord × 36 W in kW (FCD0/FCD4 = C67229/C6728C, bevestigd met de dagtellers, 1.18); LO_B1/LO_B2 = bit 1/2 van de lage byte;
// LO_NZ = lage byte ≠ 0 (00/FF-schakelaar); U16_100 = woord ÷ 100 (firmwareversie C2 0098, 1.18.5)
enum class Dec : uint8_t { S16_10, U16_10, U16, BYTE0, CLOCK, U16_36W, MD, LO, HI, LO_10, HI_S8_10, LO_HN, LO_B1, LO_B2, LO_NZ, U16_100 };
inline int decDecimals(Dec d) { return (d == Dec::S16_10 || d == Dec::U16_10 || d == Dec::LO_10 || d == Dec::HI_S8_10) ? 1 : (d == Dec::U16_36W || d == Dec::U16_100) ? 2 : 0; }
struct Reg {
  const char *key;
  const char *naam;
  uint32_t code;     // 3 bytes, bijv. 0xC4178F
  Dec dec;
  const char *unit;
  uint8_t every;     // elke n-de ronde lezen
  const char *zeker;
};
extern const Reg REGS[];
extern const size_t NREGS;
struct RegVal {
  float v = NAN;
  uint8_t raw[4] = {0};
  uint8_t len = 0;
  uint32_t okAt = 0;     // millis van laatste geldig antwoord
  uint32_t ok = 0, fail = 0;
};
extern RegVal regVals[];
struct WatchVal { uint8_t raw[8]; uint8_t len; uint32_t okAt; bool err; uint8_t exc; };
extern std::vector<WatchVal> watchVals;

struct BusStats { uint32_t req, ok, timeout, crc, exc, rounds; };
extern BusStats busStats;
extern volatile bool loriaOnline;
extern uint32_t loriaOfflineSince;
void loriaBegin();                             // start ook de bustaak
void loriaLoop();                              // één stap (wordt door de bustaak aangeroepen)
int regIndex(const char *key);
float rv(const char *key);                     // waarde of NAN
void loriaReadOnce(uint32_t code, void (*cb)(uint32_t code, bool ok, const uint8_t *d, uint8_t n, uint8_t exc));
// Expert-schrijven: 42 87 <adr> <waarde>, alleen binnen EXPERT_ADDR_MIN–MAX; cb krijgt het ruwe antwoord (echo)
static constexpr uint16_t EXPERT_ADDR_MIN = 0x8131, EXPERT_ADDR_MAX = 0x8300;
// RAM-test (1.12.1) is 29 nov negatief gebleken (Loria bevestigt, maar voert niet uit); in 1.13 weer uitgeschakeld
// Test 15 (1.13.1, positief): weekprogramma's in het werkgeheugen, woorden F94A–FA1F. Ook gebruikt door de Bediening (1.14).
// F3D6/F3DA (kamersetpoint in RAM) blijft dicht: test 13 op 29 nov was negatief.
// Test par. 36 (4 dec 2026): F1E8 = restduur geforceerde verwarmingsstop (u16, seconden). Alleen dit ene woord erbij.
inline bool expertRamTest(uint16_t a) { return (a >= 0xF94A && a <= 0xFA1F) || a == 0xF1E8; }   // werkgeheugen: geen EEPROM-slijtage
inline bool expertAddrOk(uint16_t a) { return (a >= EXPERT_ADDR_MIN && a <= EXPERT_ADDR_MAX) || expertRamTest(a); }
bool loriaWrite87(uint16_t addr, uint16_t value, void (*cb)(uint32_t code, bool ok, const uint8_t *d, uint8_t n, uint8_t exc), String &err, bool rem = true, bool force = false);
// Klok (1.16.1): alleen C4 7786 (uur/minuut), 7779 (maand/dag) en 7776 (jaar); volgens LacsapOV beschrijfbaar
inline bool clockAddrOk(uint16_t a) { return a == 0x7786 || a == 0x7779 || a == 0x7776; }
// Testen minimale draaitijd (1.16.2): alleen werkgeheugen. Soort: 0 = aanvoertemperatuur ×10, 1 = kamersetpoint ×10,
// 2 = vraag CV (lage byte van het woord FCD1/FCD0). −1 = geen testadres.
inline int testKind(uint8_t area, uint16_t a) {
  if (area == 0x87) return a == 0xF275 || a == 0xF4B5 ? 0 : a == 0xFCD0 ? 2 : -1;
  if (area == 0xC6) return a == 0x1504 ? 0 : a == 0x150F ? 1 : -1;
  if (area == 0xC4) return a == 0x356E ? 0 : -1;
  return -1;
}
inline bool ramWriteOk(uint8_t area, uint16_t a) { return (area == 0xC4 && clockAddrOk(a)) || testKind(area, a) >= 0; }
// Schrijven naar werkgeheugen buiten 87 8131–8300: de klok (C4) en de testadressen hierboven; geen EEPROM-dagteller.
bool loriaWriteRam(uint8_t area, uint16_t addr, uint16_t value, void (*cb)(uint32_t code, bool ok, const uint8_t *d, uint8_t n, uint8_t exc), String &err);
void loriaPollNow(const char *key);            // register direct opnieuw lezen (vooraan in de wachtrij)
// schrijfbewaking: dagteller per EEPROM-pagina (32 bytes) en rem per adres; bewaard in /wcount.bin
bool wrCheck(uint16_t addr, bool rem, uint8_t reserve, String &err);   // mag dit nu?
void wrCountEx(uint16_t addr, bool manual);    // manual = true: ook de schrijfrem per adres zetten; false = automatisch (telt mee, geen rem)
int wrLeft(uint16_t addr);                     // resterend vandaag voor de pagina van dit adres
void wrStatusJson(String &out);
void wrBegin();
extern volatile bool writeEnabled;             // runtime, na herstart altijd uit
extern uint32_t writeEnabledAt;
void setWriteEnabled(bool on);
extern std::atomic<uint32_t> roundsDone;       // teller; hoofdlus verwerkt elke nieuwe ronde

// ---------------------------------------------------------------- afgeleid + energie
struct Derived {
  float dT = NAN, pTh = NAN, pEl = NAN, cop = NAN;
  float pThFlow = NAN;                       // debiet × ΔT ter vergelijking (1.18)
  uint8_t pThSrc = 0;                        // 0 = geen, 1 = Loria (FCD0/FCD4), 2 = debiet × ΔT
  float copEst = NAN;                        // geschatte COP: factor × Carnot (aanvoer + 3 K, buitenunit − 6 K), alleen als de compressor draait
  bool comp = false, sww = false, defrost = false;
  uint16_t startsToday = 0;
  uint8_t defrostsToday = 0;
  uint16_t defrostSecToday = 0;
  double totCv = 0, totSww = 0, totEl = 0;   // kWh, loopt altijd op
  uint32_t pElAt = 0;
  uint32_t eAt = 0;                          // millis van laatste kWh-meterstand
  uint8_t elSrc = 0;                         // 0 = geen, 1 = vermogen (W), 2 = kWh-meter
  bool heater = false;                       // elektrische bijverwarming aan (C6 72 D6)
  bool dhwEl = false;                        // element tapwater 1,6 kW aan (87 F68A, 1.18.11, sterk; bevestiging open)
  float heaterKwhToday = NAN;                // bijverwarming vandaag volgens de Loria
  bool boost = false, emergency = false;     // boost tapwater (par. 95), noodbedrijf (par. 97)
  bool startsFromLoria = false;              // starts vandaag uit de teller van de Loria
  // compressorstatistiek vandaag (1.14)
  uint16_t runsToday = 0;                    // afgeronde draaiperiodes
  uint32_t runSecToday = 0;                  // looptijd afgeronde periodes
  uint32_t runMinSec = 0, runMaxSec = 0, lastRunSec = 0;
  uint32_t curRunSec = 0;                    // lopende periode
  float loadAvgToday = NAN;                  // gemiddelde compressorlast tijdens draaien (%)
  double loadSum = 0, loadT = 0;             // som last·s en s
  uint8_t defrostSrc = 0;                    // 0 = koudemiddel/ΔT, 1 = vraag verwarmingskanaal (FCD0)
  uint32_t lastDefrostSec = 0;
  const char *fase = "Onbekend";
};
extern Derived der;
void derivedUpdate();                          // na elke ronde (hoofdlus)
void derivedSetElectric(float watt);           // vanuit elke taak; wordt in de hoofdlus verwerkt
void derivedSetEnergy(float kwh);              // tellerstand kWh-meter, idem
void derivedApplyPending();
void derivedSave();
void derivedLoad();
void derivedNewDay();

// ---------------------------------------------------------------- slim stoken: externe invoer en prijsplan (1.15.1)
// De oude blokstook via het kamersetpoint is verwijderd. Wat blijft: prijzen, netvermogen en kamertemperaturen
// inlezen (MQTT) en een 24-uursplan met prijsklassen; de pauzes (pause.cpp) gebruiken dat.
struct BsInfo {
  bool timeOk = false, havePrices = false;
  float netW = NAN;               // NAN = geen verse waarde (2 min)
  float roomMin = NAN, roomMax = NAN, tAvg = NAN;
  uint32_t hour0 = 0;             // epoch van het eerste uur in het plan
  float planPrice[24];
  int8_t pzCls[24] = {};          // prijsklasse per uur (−1 goedkoop, 0 normaal, 1 duur): goedkoopste en duurste 30 %
  uint16_t pricesAhead = 0;       // aantal bekende uurprijzen vanaf nu
  uint32_t pricesUntil = 0;       // epoch einde laatste bekende uur
  float priceDayAvg = NAN;
  float heatToday = 0, heatPriced = 0, costHeat = 0, heatExpensive = 0;   // CV-warmte vandaag (kWh) en kosten (€)
  uint32_t pauseSecExpensive = 0; // seconden pauze in dure uren vandaag
};
extern BsInfo bsInfo;
void bsSetNetPower(float w);                   // MQTT-invoer (W, negatief = teruglevering)
void bsSetPrices(const String &json);          // MQTT-invoer (uur- of kwartierprijzen)
void bsSetRoomMin(float c);                    // MQTT-invoer
void bsSetRoomMax(float c);
void bsSlimJson(String &out);                  // /api/v1/slim en MQTT slim/plan
extern std::atomic<bool> bsPlanChanged;
void bsStep();                                 // na elke leesronde (hoofdlus)
uint8_t bsSampleByte();                        // 5-minuutwaarden: vroeger blokstook, nu altijd 0x0F (geen)

// ---------------------------------------------------------------- pauzes (par. 36-timer, RAM F1E8)
// F1E8 = resterende geforceerde verwarmingsstop in seconden. Schrijven werkt alleen als par. 36 (87 8292) > 0.
// Blokkeert alleen CV; tapwater gaat door. De pomp loopt ~3 min na en staat daarna stil tot de pauze voorbij is.
struct PzInfo {
  bool active = false, own = false, fault = false;   // F1E8 > 0; door Loribus gestart; 3× niet overgenomen
  uint16_t remain = 0;                               // seconden volgens de Loria
  float par36 = NAN;                                 // °C/h
  const char *why = "";                              // reden van de lopende (eigen) pauze
  const char *last = "";                             // laatste beslissing van de automaat
  uint16_t countToday = 0;                           // eigen pauzes vandaag
  uint32_t secToday = 0;                             // geplande seconden automatische pauzes vandaag
  int8_t priceCls = 0;                               // −1 goedkoop, 0 normaal, 1 duur (uit het plan)
  float netW = NAN;
  int8_t band = -1;                                  // huidige band buitentemperatuur (lerende pendelrem)
};
extern PzInfo pzInfo;
void pzSave();                                       // geleerde tabel naar NVS (alleen als gewijzigd); voor een herstart
void pzLearnReset();                                 // geleerde pauzes wissen
uint32_t pzLearnSeq();                               // verandert bij elke aanpassing van de tabel (MQTT)
void pzLearnJson(JsonArray a);
void pzStep();                                       // na elke leesronde (hoofdlus)
bool pzStart(uint32_t sec, const char *why, bool manual, String &err);   // 0 = stoppen
void pzJson(JsonObject o);


// ---------------------------------------------------------------- expert: waarde schrijven (achter een code)
bool expertCmd(const String &action, const String &pin, const String &addr, const String &value, bool force, String &err);
void expertStatusJson(String &out);
void expertLoop();                              // hoofdlus

// ---------------------------------------------------------------- historie
#pragma pack(push, 1)
struct DayRec {               // 48 bytes, één per dag
  uint32_t ymd;               // 20261114
  float heatCv, heatSww, elec;          // kWh
  float tOutAvg, tOutMin, tOutMax;      // °C
  float tSupAvg, tDhwAvg;               // °C
  uint16_t starts;            // compressorstarts
  uint16_t compMin;           // compressor-minuten
  uint16_t swwMin;            // minuten tapwaterbedrijf
  uint16_t samples;           // aantal 1-minuutmetingen
  uint16_t flags;             // bit0 = onvolledige dag, bit1 = elec is een schatting (1.18.6)
  uint8_t defrosts;           // aantal ontdooicycli
  uint8_t defrostMin;         // minuten ontdooien
};
struct Sample {               // 24 bytes, elke 5 minuten
  uint32_t t;                 // unix-tijd
  int16_t sup, ret, dhw, out, target;   // °C x 10
  uint16_t flow;              // L/min x 10
  int16_t pTh;                // W
  int16_t pEl;                // W (-1 = onbekend)
  uint8_t fase, stap;
  uint8_t defrost;            // 1 = ontdooien in dit interval
  uint8_t bs;                 // blokstook: fase << 4 | (kamersetpoint − 16) × 2 (15 = geen)
};
#pragma pack(pop)
static_assert(sizeof(DayRec) == 48, "DayRec");
static_assert(sizeof(Sample) == 24, "Sample");
constexpr size_t RECENT_N = 14 * 24 * 12;     // 14 dagen à 5 min
void historyBegin();
void historyLoop();                           // elke seconde aanroepen
size_t historyDayCount();
bool historyTimeValid();
String todayJson();
// ---------------------------------------------------------------- afwijkingsdetectie (1.18.19, anomaly.cpp)
void anomBegin();
void anomLoop();                              // hoofdlus
void anomNewDay();                            // na de dagafsluiting
void anomRelearn();
void anomFlush();
void anomJson(JsonObject o);
String anomAlertText();
String scopJson();                           // 1.18.15: SCOP seizoen (vanaf 1 sept), 30 en 7 dagen
float scopValue(int win);                    // 0 = seizoen, 30, 7; NAN zonder gegevens
uint16_t scopMeasDays();                     // dagen in het seizoen met gemeten stroom
uint16_t scopDays();                         // dagen in het seizoen met stroom (gemeten of geschat)
uint32_t scopSeq();                          // telt op bij elke herberekening
void historyFlush();                          // alles naar flash (voor herstart/update)
extern Sample *recent;                        // ringbuffer in PSRAM
extern size_t recentHead, recentCount;

// ---------------------------------------------------------------- bediening: bedrijfsstanden, setpoints, weekprogramma's
// Bedrijfsstand (8241 / 8243, lage byte): 0 = uit, 1 = afwezig (niet via Loribus), 2 = eco, 3 = comfort, 4 = PROG
void ctlBegin();
void ctlLoop();                                // hoofdlus
bool ctlCmd(const String &action, const String &key, float value, String &err);   // action: write | heat_now | heat_stop | refresh
void ctlJson(String &out, bool full);         // full = met weekprogramma's (GET /api/v1/ctl); anders kort (state/MQTT)
const char *ctlModeName(int m);
String ctlLegError();                            // antilegionella-automaat: laatste fout ("" = geen)
String ctlProgText(bool sww);                    // bijv. "PROG · comfort tot 18:30, daarna eco"
uint32_t ctlJobSeq();
String ctlJobResultJson();
int ctlModeFromText(const String &s);            // "uit"/"eco"/"comfort"/"prog" of 0/2/3/4 → code, −1 = ongeldig
bool ctlProgSet(int blk, const uint8_t *monFirst42, bool keep, String &err);   // weekprogramma naar het werkgeheugen (maandag eerst)
bool ctlProgLead(int lead, String &err);         // 0 = display leidend, 1 = Loribus leidend (bewaakt en zet terug)
String ctlProgCompact(int blk);                  // "ma-vr 06:00-22:00; za-zo 08:00-23:00" (zelfde vorm als ctlProgParse)
bool ctlProgParse(int blk, const String &txt, uint8_t *monFirst42, String &err);   // "ma-vr 06:00-22:00; za,zo 08:00-23:00"
// tijdstip (millis) van de laatste externe invoer, voor de controle op de webpagina
struct InputAt { std::atomic<uint32_t> net{0}, prices{0}, roomMin{0}, roomMax{0}, elec{0}, energy{0}; };
extern InputAt inputAt;

// ---------------------------------------------------------------- volglijst-trend (1-minuutwaarden, 7 dagen)
constexpr int WT_SLOTS = 32;
constexpr size_t WT_N = 7 * 24 * 60;
#pragma pack(push, 1)
struct WtRow {                // 72 bytes, één per minuut
  uint32_t t;                 // unix-tijd (hele minuut)
  uint32_t mask;              // bit n = kolom n geldig
  uint16_t v[WT_SLOTS];       // ruwe 16-bit waarde (eerste byte van het antwoord = hoog)
};
struct WtHdr {                // 268 bytes
  uint32_t magic, head, count;
  uint32_t code[WT_SLOTS];    // code per kolom (0 = vrij)
  uint32_t since[WT_SLOTS];   // vanaf deze tijd hoort de kolom bij deze code
};
#pragma pack(pop)
static_assert(sizeof(WtRow) == 72, "WtRow");
static_assert(sizeof(WtHdr) == 268, "WtHdr");
extern WtRow *wtRows;
extern WtHdr wtHdr;
void wtBegin();
void wtLoop();                                // elke seconde (hoofdlus)
void wtFlush();                               // naar flash (elk uur, voor herstart/update)
void wtClear();
void wtRequestClear();                        // vanuit de webtaak; wordt in de hoofdlus uitgevoerd
size_t wtRange(uint32_t from, size_t &start);  // aantal rijen vanaf 'from' en de eerste index

// ---------------------------------------------------------------- meldingen
enum AlertId : uint8_t { AL_OFFLINE, AL_DHW_COLD, AL_STARTS, AL_DEFROST, AL_SUPPLY_HIGH, AL_ROLLBACK, AL_EMERGENCY, AL_CLOCK, AL_PAUSE, AL_PZ_NOEFFECT, AL_LEGIONELLA, AL_FAULT, AL_ANOMALY, AL_N };
struct AlertDef { const char *key, *naam; };
extern const AlertDef ALERTS[AL_N];
extern volatile bool alertActive[AL_N];
void alertsUpdate();                          // elke ronde + elke minuut
void alertRaise(AlertId id, const char *text);
void alertSet(AlertId id, bool on, const char *text);   // doorlopende melding vanuit een andere module (hoofdlus)   // eenmalige melding (bijv. teruggevallen)
String alertsJson();
String faultText(int code);                  // 1.18.15: "Er76 – Hydraulisch debiet zwak" (leeg bij 0)
int faultActive();                           // 1.18.15: actieve foutcode (na 2 gelijke metingen), 0 = geen

// ---------------------------------------------------------------- netwerk
void netBegin();                              // WiFi + start MQTT-taak
void netLoop();                               // WiFi/DNS/mDNS in de hoofdlus
bool wifiOk();
bool apActive();
bool mqttOk();
void mqttRequestPublish();                    // toestand publiceren (door de MQTT-taak)
void mqttPublishDay(const String &json);
void mqttPublishAlert(AlertId id, bool on, const char *text);
void mqttRequestDiscovery();
String stateJson();
void webBegin();
void webLoop();
void wsBroadcast(const String &s);

// ---------------------------------------------------------------- LED's / knop
void ledsBegin();
void ledsLoop();
void ledRoundBlue();                          // blauw 1 s aan bij de start van een leesronde
bool ledsAllowed();                           // LED's aan en geen nachtstand
float usbVolt();

// ---------------------------------------------------------------- firmware-terugval
void otaCheckBoot();                          // bij start: draait er een nieuwe, ongeteste versie?
void otaHealthLoop();                         // keurt de nieuwe versie goed of valt terug
const char *otaStatus();
void otaBeforeReboot();

// firmware-upload bezig: bus, MQTT en live-updates pauzeren zodat alle rekentijd en wifi naar de upload gaat
extern std::atomic<bool> otaActive;
extern volatile uint32_t otaLastData;

extern volatile bool rebootRequested;
extern uint32_t rebootAt;
inline void requestReboot(uint32_t ms = 800) { rebootAt = millis() + ms; rebootRequested = true; }
String fmtHex(const uint8_t *d, size_t n);
