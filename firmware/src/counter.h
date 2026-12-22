// Controle op tellers die alleen mogen oplopen (Loria-dagteller warmte, kWh-meter via MQTT)
// Losse logica zonder Arduino-afhankelijkheden, zodat hij ook op de pc getest kan worden.
//
// Regels:
//  - Een stap omhoog wordt alleen meegeteld als die past bij het maximale vermogen
//    (maxKw x verstreken tijd + marge). Eén rare waarde (verschoven frame, storing op de bus)
//    wordt dus genegeerd; de volgende goede waarde telt gewoon weer verder.
//  - Een grote sprong (omhoog of omlaag) wordt pas geaccepteerd als dezelfde nieuwe reeks
//    CONFIRM_N rondes achter elkaar terugkomt en daarbinnen zelf geloofwaardig oploopt.
//      * omlaag = de teller is gereset (nieuwe dag op de Loria, kWh-meter vervangen):
//        bij een dagteller (resetAdds) telt de waarde sinds de reset mee, mits die past
//        bij de tijd sinds de laatste goede waarde.
//      * omhoog = nieuw beginpunt (bijv. na lange tijd zonder verbinding): niets meetellen.
//  - Waarden buiten 0..maxAbs worden altijd genegeerd.
#pragma once
#include <stdint.h>
#include <math.h>

struct CounterGuard {
  enum Ev : uint8_t { NONE, FIRST, REJECT, RESET, REBASE };
  float maxKw = 20.0f;        // hoger vermogen kan dit apparaat niet leveren
  float maxAbs = 300.0f;      // hoogste zinnige tellerwaarde
  bool resetAdds = true;      // dagteller: na een reset telt de nieuwe waarde mee
  static constexpr uint8_t CONFIRM_N = 3;
  static constexpr float SLACK = 0.15f;   // kWh, afronding van de teller (0,1) plus marge
  static constexpr float UNKNOWN_MAX = 30.0f;   // na opstarten (tijd sinds laatste waarde onbekend)

  float last = NAN;           // laatst geaccepteerde waarde (wordt bewaard in flash)
  uint32_t lastAt = 0;        // millis van de laatst geaccepteerde waarde, 0 = onbekend
  float cand = NAN;           // kandidaat na een sprong
  uint32_t candAt = 0;
  uint8_t candN = 0;
  float candFirst = NAN;

  float maxInc(uint32_t now, uint32_t since) const {
    if (!since) return UNKNOWN_MAX;
    return maxKw * (float) (now - since) / 3.6e6f + SLACK;
  }

  // Verwerkt een nieuwe tellerstand; geeft terug hoeveel kWh erbij moet. ev = wat er gebeurde.
  double step(float v, uint32_t now, Ev &ev) {
    ev = NONE;
    if (isnan(v) || v < 0 || v > maxAbs) { ev = REJECT; return 0; }
    if (!now) now = 1;
    if (isnan(last)) { last = v; lastAt = now; ev = FIRST; return 0; }
    float d = v - last;
    if (d >= -0.05f && d <= maxInc(now, lastAt)) {        // normaal verloop
      candN = 0;
      last = v > last ? v : last;
      lastAt = now;
      return d > 0 ? d : 0;
    }
    // sprong: als kandidaat volgen
    if (candN && v >= cand - 0.05f && v - cand <= maxInc(now, candAt)) candN++;
    else { candN = 1; candFirst = v; }
    cand = v;
    candAt = now;
    if (candN < CONFIRM_N) { ev = REJECT; return 0; }
    // bevestigd
    double add = 0;
    if (v < last) {
      ev = RESET;
      if (resetAdds && v <= maxInc(now, lastAt)) add = v;
    } else {
      ev = REBASE;
    }
    last = v;
    lastAt = now;
    candN = 0;
    return add;
  }
};
