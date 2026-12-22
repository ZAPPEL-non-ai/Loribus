// Meldingen: worden actief/inactief en gaan naar MQTT (loribus/melding/...), logboek en webpagina
#include "loribus.h"
#include "storingen_gen.h"

const AlertDef ALERTS[AL_N] = {
  {"loria_offline", "Loria reageert niet"},
  {"tapwater_koud", "Tapwater te koud"},
  {"veel_starts", "Veel compressorstarts"},
  {"veel_ontdooien", "Veel ontdooicycli"},
  {"aanvoer_hoog", "Aanvoer te warm"},
  {"teruggevallen", "Firmware teruggevallen"},
  {"noodbedrijf", "Noodbedrijf actief"},
  {"klok_afwijking", "Klok Loria wijkt af"},
  {"pauze", "Pauze niet overgenomen"},
  {"pendelrem_helpt_niet", "Pendelrem helpt niet"},
  {"antilegionella_geblokkeerd", "Antilegionella geblokkeerd"},   // 1.18.4
  {"storing_loria", "Storing Loria"},                              // 1.18.15: foutcode op het display (87 FCF5)
  {"afwijking", "Afwijking gedrag"},                               // 1.18.19: afwijkingsdetectie
};
volatile bool alertActive[AL_N] = {};
static String alertText[AL_N];
static uint32_t coldSince = 0, hotSince = 0, oneShotAt[AL_N] = {};
static void faultUpdate();

static void setAlert(AlertId id, bool on, const String &text) {
  if (alertActive[id] == on) return;
  alertActive[id] = on;
  alertText[id] = on ? text : String("");
  logf(on ? 'W' : 'I', "melding", "%s: %s", ALERTS[id].naam, on ? text.c_str() : "opgeheven");
  mqttPublishAlert(id, on, text.c_str());
}

void alertRaise(AlertId id, const char *text) {
  oneShotAt[id] = millis() ? millis() : 1;
  setAlert(id, true, text);
}

void alertSet(AlertId id, bool on, const char *text) { setAlert(id, on, String(text)); }

void alertsUpdate() {
  uint32_t now = millis();
  char b[96];
  // Loria offline
  bool off = cfg.alOfflineMin && !loriaOnline && loriaOfflineSince && (int32_t) (now - loriaOfflineSince) > (int32_t) (cfg.alOfflineMin * 60000UL);
  snprintf(b, sizeof b, "geen antwoord sinds %lu minuten", (unsigned long) (loriaOfflineSince ? (now - loriaOfflineSince) / 60000 : 0));
  setAlert(AL_OFFLINE, off, b);
  // tapwater 30 min onder de grens
  float dhw = rv("tapwater");
  if (cfg.alDhwMin > 0 && !isnan(dhw) && dhw < cfg.alDhwMin) { if (!coldSince) coldSince = now ? now : 1; }
  else coldSince = 0;
  snprintf(b, sizeof b, "%.1f °C, grens %.1f °C", isnan(dhw) ? 0.0f : dhw, cfg.alDhwMin);
  setAlert(AL_DHW_COLD, coldSince && now - coldSince > 30UL * 60000, b);
  // compressorstarts
  snprintf(b, sizeof b, "%u starts vandaag, grens %u", der.startsToday, cfg.alStartsMax);
  setAlert(AL_STARTS, cfg.alStartsMax && der.startsToday > cfg.alStartsMax, b);
  // ontdooien
  snprintf(b, sizeof b, "%u keer vandaag, grens %u", der.defrostsToday, cfg.alDefrostMax);
  setAlert(AL_DEFROST, cfg.alDefrostMax && der.defrostsToday > cfg.alDefrostMax, b);
  // aanvoer 5 min boven de grens (1.15: per kanaal). Tapwater: vaste grens. CV: par. 32 (max. aanvoer) + marge;
  // tot 15 min na tapwater geldt nog de tapwatergrens (het water in de leidingen is dan nog heet)
  static uint32_t lastDhwAt = 0;
  {
    float kan = rv("kanaal"), vs = rv("vraag_sww");
    if (der.sww || (!isnan(kan) && (int) kan == 0x50) || (!isnan(vs) && vs > 0)) lastDhwAt = now ? now : 1;
  }
  bool dhwCh = lastDhwAt && now - lastDhwAt < 15UL * 60000;
  float sup = rv("aanvoer"), p32 = rv("max_aanvoer");
  float lim = dhwCh ? cfg.alSupDhw : (cfg.alSupCvMargin > 0 ? (isnan(p32) ? 45.0f : p32) + cfg.alSupCvMargin : 0);
  if (lim > 0 && !isnan(sup) && sup > lim) { if (!hotSince) hotSince = now ? now : 1; }
  else hotSince = 0;
  snprintf(b, sizeof b, "%.1f °C, grens %.1f °C (%s)", isnan(sup) ? 0.0f : sup, lim, dhwCh ? "tapwater" : "verwarming");
  setAlert(AL_SUPPLY_HIGH, hotSince && now - hotSince > 5UL * 60000, b);
  // noodbedrijf (par. 97): de warmtepomp draait dan alleen op het elektrische element
  setAlert(AL_EMERGENCY, loriaOnline && der.emergency, "parameter 97 staat aan; verwarmen gaat via het elektrische element");
  // antilegionella (par. 73, vrijdag 03:00) heeft het element voor tapwater nodig; met par. 8 = 1 mislukt de cyclus
  // en geeft de Loria na 3 pogingen fout 148 (handleiding Loria duo 6000)
  // 1.18.5: met de automaat (cfg.legAuto) is die combinatie normaal; dan alleen een melding als de automaat faalt
  {
    float p73 = rv("par73"), p8 = rv("par8");
    String le = ctlLegError();
    bool manual = loriaOnline && p73 == 1 && p8 == 1 && !cfg.legAuto;
    setAlert(AL_LEGIONELLA, manual || le.length(),
             manual ? String("par. 73 (antilegionella) staat aan, maar par. 8 verbiedt het element voor tapwater; na 3 mislukte pogingen fout 148")
                    : String("automaat par. 8: ") + le);
  }
  faultUpdate();
  { String at = anomAlertText(); setAlert(AL_ANOMALY, at.length() > 0, at); }
  // eenmalige meldingen vervallen na 24 uur
  for (int i = 0; i < AL_N; i++)
    if (oneShotAt[i] && now - oneShotAt[i] > 24UL * 3600 * 1000) { oneShotAt[i] = 0; setAlert((AlertId) i, false, ""); }
}

// ---------------------------------------------------------------- 1.18.15: storingscode van het display
static int faultCode = 0, faultCand = -1, faultSeen = 0;

static const LoriaFault *faultFind(int code) {
  for (size_t i = 0; i < LORIA_FAULTS_N; i++) if (LORIA_FAULTS[i].code == code) return &LORIA_FAULTS[i];
  return nullptr;
}

String faultText(int code) {
  if (code <= 0) return String("");
  const LoriaFault *f = faultFind(code);
  return "Er" + String(code) + " – " + (f ? f->tekst : "onbekende code (niet in de handleiding)");
}

int faultActive() { return faultCode; }

// Een nieuwe code geldt pas na 2 gelijke metingen achter elkaar (één verkeerd gelezen byte geeft geen melding)
static void faultUpdate() {
  static int idx = regIndex("storing_code");
  static uint32_t lastAt = 0;
  float x = rv("storing_code");
  if (!loriaOnline || isnan(x) || idx < 0) return;
  uint32_t at = regVals[idx].okAt;
  if (at == lastAt) return;                 // alleen nieuwe metingen tellen (alertsUpdate draait ook elke minuut)
  lastAt = at;
  int c = (int) x;
  if (c == faultCode) { faultCand = -1; faultSeen = 0; return; }
  if (c != faultCand) { faultCand = c; faultSeen = 1; return; }
  if (++faultSeen < 2) return;
  faultCode = c;
  faultCand = -1; faultSeen = 0;
  if (c) {
    const LoriaFault *f = faultFind(c);
    String t = faultText(c);
    if (f) { t += f->groot ? " (grote fout: veiligheidsmodus)" : " (kleine fout)"; if (*f->oorzaak) { t += ". "; t += f->oorzaak; } }
    setAlert(AL_FAULT, false, "");          // bij een andere code: oude melding eerst opheffen
    setAlert(AL_FAULT, true, t);
  } else {
    setAlert(AL_FAULT, false, "");
  }
}

String alertsJson() {
  String s = "[";
  for (int i = 0; i < AL_N; i++) {
    if (!alertActive[i]) continue;
    if (s.length() > 1) s += ',';
    String t = alertText[i];
    t.replace("\"", "'");
    s += "{\"id\":\"" + String(ALERTS[i].key) + "\",\"naam\":\"" + ALERTS[i].naam + "\",\"tekst\":\"" + t + "\"}";
  }
  return s + "]";
}
