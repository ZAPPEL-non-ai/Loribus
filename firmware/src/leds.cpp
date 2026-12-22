// LED's (blauw = vraag aan de Loria, rood = storing) en de BOOT-knop
#include "loribus.h"
#include <time.h>

static uint32_t blueOffAt = 0, redPhaseAt = 0, btnDownAt = 0;
static bool btnWasDown = false, longDone = false;

void ledsBegin() {
  pinMode(PIN_LED_BLAUW, OUTPUT);
  pinMode(PIN_LED_ROOD, OUTPUT);
  digitalWrite(PIN_LED_BLAUW, LOW);
  digitalWrite(PIN_LED_ROOD, LOW);
  pinMode(PIN_BOOT, INPUT_PULLUP);
  analogSetPinAttenuation(PIN_VBUS, ADC_11db);
}

// LED's aan en niet in de nachtstand
bool ledsAllowed() {
  if (!cfg.leds) return false;
  if (!cfg.ledNight || !historyTimeValid()) return true;
  time_t t = time(nullptr);
  struct tm tm;
  localtime_r(&t, &tm);
  uint16_t m = tm.tm_hour * 60 + tm.tm_min, a = cfg.ledNightFrom, b = cfg.ledNightTo;
  bool night = a <= b ? (m >= a && m < b) : (m >= a || m < b);
  return !night;
}

// Eén rustige puls van 1 s per leesronde (in plaats van een flits per vraag)
void ledRoundBlue() {                       // vanuit de bustaak
  if (!loriaOnline || !ledsAllowed()) return;
  digitalWrite(PIN_LED_BLAUW, HIGH);
  blueOffAt = millis() + 1000;
}

float usbVolt() {
  return analogReadMilliVolts(PIN_VBUS) * 5.681f / 1000.0f;   // (220k + 47k) / 47k
}

void ledsLoop() {
  uint32_t now = millis();
  if (blueOffAt && (int32_t) (now - blueOffAt) >= 0) { digitalWrite(PIN_LED_BLAUW, LOW); blueOffAt = 0; }

  bool fault = !wifiOk() || !loriaOnline || (cfg.mqttEnabled && !mqttOk());
  static bool allowed = true;
  static uint32_t allowedAt = 0;
  if (now - allowedAt > 1000) { allowedAt = now; allowed = ledsAllowed(); }
  if (allowed && fault) {
    uint32_t ph = (now - redPhaseAt) % 1000;
    digitalWrite(PIN_LED_ROOD, ph < 150 ? HIGH : LOW);       // 1 x per seconde knipperen
  } else {
    digitalWrite(PIN_LED_ROOD, LOW);
    redPhaseAt = now;
  }
  if (!allowed) digitalWrite(PIN_LED_BLAUW, LOW);

  // BOOT-knop: kort = LED's aan/uit, 3 s = herstart, 10 s = fabrieksinstellingen
  bool down = digitalRead(PIN_BOOT) == LOW;
  if (down && !btnWasDown) { btnDownAt = now; longDone = false; }
  if (down && !longDone && now - btnDownAt > 10000) {
    longDone = true;
    configFactoryReset();
    requestReboot(500);
  }
  if (!down && btnWasDown && !longDone) {
    uint32_t held = now - btnDownAt;
    if (held > 3000) { logf('I', "knop", "BOOT 3 s: herstart"); requestReboot(200); }
    else if (held > 40) {
      cfg.leds = !cfg.leds;
      configSave();
      logf('I', "knop", "LED's %s", cfg.leds ? "aan" : "uit");
    }
  }
  btnWasDown = down;
}
