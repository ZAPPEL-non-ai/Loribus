// Lerende pendelrem (1.16) – rekenkern zonder Arduino-afhankelijkheden (los te testen op de pc)
//
// Per band buitentemperatuur van 2 K wordt de pauze bijgehouden die nodig is om het doel (minimale runtijd) te halen.
//  - Pauze na een korte run: geleerde pauze × deel, met deel = (doel − run) / (0,8 × doel), max. 1.
//    Een run van ≤ 20 % van het doel krijgt de volle pauze; hoe dichter bij het doel, hoe korter.
//  - Leren van de run na een automatische pauze:
//      run < doel        → pauze × min(1,5; doel / run), hooguit +15 min per stap
//      run > 1,5 × doel  → pauze 10 % korter (minimaal 5 min)
//      daartussen        → zo laten
//  - Controle: wordt de run na de pauze 5 keer achter elkaar niet langer dan de korte run ervoor (+10 % en +30 s),
//    dan gaat de band uit (de pauze helpt daar niet; oorzaak ligt elders).
#pragma once
#include <stdint.h>
#include <math.h>

namespace pzl {

constexpr int NB = 15;                 // banden −10…+20 °C (onder −10 en boven +20 vallen in de buitenste band)
constexpr float T0 = -10.0f, BW = 2.0f;
constexpr uint16_t MIN_PAUSE_S = 300;  // korter dan 5 min heeft geen zin (de Loria wacht zelf al 3 min)
constexpr uint8_t FAIL_MAX = 5;

struct Band {
  uint16_t pauseS = 0;                 // geleerde pauze (s); 0 = nog niet gezet (startwaarde gebruiken)
  uint16_t runAvgS = 0;                // gemiddelde run na een pauze (s, voortschrijdend)
  uint16_t n = 0;                      // aantal leermomenten
  uint8_t fail = 0;                    // keren achter elkaar zonder effect
  uint8_t off = 0;                     // 1 = band uit (pauze hielp niet)
  int8_t lastAdj = 0;                  // laatste aanpassing: +1 langer, −1 korter, 0 gelijk
  uint8_t pad = 0;
  uint32_t lastAt = 0;                 // unix-tijd van de laatste aanpassing
};
static_assert(sizeof(Band) == 16, "Band");

inline int bandOf(float t) {
  if (isnan(t)) return -1;
  int b = (int) floorf((t - T0) / BW);
  return b < 0 ? 0 : b >= NB ? NB - 1 : b;
}
inline float bandLo(int b) { return T0 + b * BW; }

inline uint16_t pauseOf(const Band &x, uint16_t startS) { return x.pauseS ? x.pauseS : startS; }

// Pauze (s) na een run van 'run' s bij doel 'target' s; 0 = geen pauze nodig
inline uint32_t pauseFor(const Band &x, uint16_t startS, uint32_t run, uint32_t target) {
  if (!target || run >= target || x.off) return 0;
  float sc = (float) (target - run) / (0.8f * target);
  if (sc > 1) sc = 1;
  return (uint32_t) (pauseOf(x, startS) * sc + 0.5f);
}

// Leren van de run 'r' na een automatische pauze; 'before' = de korte run die tot de pauze leidde.
// Geeft de aanpassing terug (+1, −1, 0). maxS = langste pauze per keer.
inline int8_t learn(Band &x, uint16_t startS, uint32_t r, uint32_t before, uint32_t target, uint32_t maxS, uint32_t now) {
  uint32_t p = pauseOf(x, startS);
  x.n = x.n < 65535 ? x.n + 1 : x.n;
  x.runAvgS = x.n == 1 ? (uint16_t) (r > 65535 ? 65535 : r) : (uint16_t) fminf(65535.0f, 0.7f * x.runAvgS + 0.3f * r);
  uint32_t np = p;
  if (r < target) {
    float f = (float) target / (float) (r < 60 ? 60 : r);
    if (f > 1.5f) f = 1.5f;
    np = (uint32_t) (p * f + 0.5f);
    if (np > p + 900) np = p + 900;
    bool helped = r > before + before / 10 + 30;
    x.fail = helped ? 0 : (uint8_t) (x.fail + 1);
    if (x.fail >= FAIL_MAX) x.off = 1;
  } else {
    x.fail = 0;
    if (r > target + target / 2) { np = (uint32_t) (p * 0.9f + 0.5f); if (np < MIN_PAUSE_S) np = MIN_PAUSE_S; }
  }
  if (np > maxS) np = maxS;
  if (np < MIN_PAUSE_S) np = MIN_PAUSE_S;
  x.lastAdj = np > p ? 1 : np < p ? -1 : 0;
  x.pauseS = (uint16_t) np;
  x.lastAt = now;
  return x.lastAdj;
}

}  // namespace pzl
