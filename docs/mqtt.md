# MQTT

Loribus speaks plain MQTT, so anything that can read and write MQTT works with it: Home Assistant, Homey, openHAB, Domoticz, Node-RED, ioBroker, Telegraf/InfluxDB or your own scripts.

The topic prefix is configurable (default `loribus`). Topic names are Dutch; the table explains each one.

- **Read:** every value is published retained on `loribus/<name>`, plus everything in one JSON message on `loribus/state` (every round, 15 s).
- **Write:** commands on `loribus/set/<name>`. Writing on/off, LEDs and restart always work. Everything else needs **Settings → MQTT → "Allow control via MQTT"**. Setpoints and modes go to the EEPROM and also need **"Allow writing to Loria"**; schedules and pauses go to working memory and don't.
- **Input:** measurements from outside on `loribus/invoer/<name>` (number or JSON).
- **Availability:** `loribus/status` = `online` / `offline` (last will).

## Discovery

| System | How |
|---|---|
| Home Assistant | Settings → MQTT → "Automatic discovery" on. Loribus appears as a device with sensors, alerts, switches and a restart button; with MQTT control on, also selects for the modes, numbers for the setpoints and a "heat now" switch. |
| openHAB | MQTT binding with a broker Thing (Home Assistant discovery is recognised). |
| Domoticz | Hardware "MQTT Auto Discovery Client Gateway", prefix `homeassistant`. |
| Homey | App "MQTT Client" on the same broker, flows on the topics below. |
| Node-RED | `mqtt in` / `mqtt out` nodes on the same topics. |
| InfluxDB/Grafana | Telegraf `mqtt_consumer` on `loribus/state`, `data_format = "json"`. |

## Published topics

| Topic | Meaning |
|---|---|
| `status` | `online` / `offline` |
| `state` | everything in one JSON message |
| `aanvoer`, `retour`, `tapwater`, `buiten`, `buiten_gem` | supply, return, hot water, outdoor, outdoor average (°C) |
| `debiet` | flow (L/min) |
| `gewenste_aanvoer`, `aanvoerdoel` | requested / active supply target (°C) |
| `gewenste_kamer`, `kamer_comfort`, `kamer_eco` | active room setpoint, comfort, eco (°C) |
| `sww_comfort`, `sww_eco`, `sww_setpoint` | hot water comfort, eco, active setpoint (°C) |
| `compressor_last` | compressor load (%) |
| `thermisch_vermogen` | heat output (kW), from the Loria; `thermisch_vermogen_debiet` = flow × ΔT |
| `cop_geschat` | estimated COP (factor × Carnot); 0 when the compressor is off |
| `cop`, `elektrisch_vermogen`, `elektrisch_totaal` | measured COP, power (W), energy (kWh) – only with an external meter |
| `delta_t`, `compressorstarts_vandaag`, `warmte_cv_totaal`, `warmte_sww_totaal` | ΔT, starts today, heat totals (kWh) |
| `compressor/...` | run periods, run time, load |
| `bedrijfsfase` | operating phase as text |
| `compressor`, `tapwater_actief`, `ontdooien`, `bijverwarming_aan`, `element_tapwater_aan`, `loria_verbonden`, `schrijven` | `ON` / `OFF` |
| `par7`, `par8`, `par71`, `par72`, `par73`, `par79` | installer parameters (read every 10 min) |
| `modus_cv_tekst`, `modus_tapwater_tekst`, `programma/...`, `nu_opwarmen`, `klok_afwijking_min` | modes, schedules, heat-now state, clock drift |
| `storing_code` | fault code on the display (`76` = Er76), `0` = none |
| `storing_tekst` | fault text, e.g. `Er76 – Hydraulisch debiet zwak`; empty = none |
| `scop_seizoen`, `scop_30d`, `scop_7d`, `scop_gemeten_dagen`, `scop_dagen` | SCOP for the season / 30 / 7 days, number of measured days (updated daily) |
| `afwijking` | anomaly detection state (JSON) |
| `dag` | yesterday's totals at midnight (JSON) |
| `melding` | JSON for each new alert: `{"id","naam","tekst","tijd"}` |
| `melding/<id>` | `ON` / `OFF` per alert, e.g. `melding/storing_loria`, `melding/afwijking` |
| `pauze/actief`, `pauze/rest_s`, `pauze/reden`, `pauze/laatste`, `pauze/vandaag_aantal`, `pauze/vandaag_auto_min` | heating pause |
| `pauze/geleerd` | learned pauses per outdoor band (JSON) |
| `slim/plan` | prices and price classes for the next 24 h (JSON) |
| `bediening/resultaat` | result of each command: `{"key","value","result":"OK\|AFWIJKING\|GELIJK\|FOUT\|GEWEIGERD","msg","t"}` |

## Commands

Always available:

| Topic | Payload |
|---|---|
| `set/leds` | `ON` / `OFF` |
| `set/schrijven` | `ON` / `OFF` (allow writing to the Loria, auto-off after 15 min) |
| `set/herstart` | `1` |

With "Allow control via MQTT":

| Topic | Payload |
|---|---|
| `set/modus_cv`, `set/modus_tapwater` | `uit` / `eco` / `comfort` / `prog` (or `0` / `2` / `3` / `4`) |
| `set/kamer_comfort` | 16–24 °C, step 0.5 |
| `set/kamer_eco` | 16–24 °C, step 0.5, not above comfort |
| `set/sww_comfort` | 45–60 °C |
| `set/sww_eco` | 35–50 °C |
| `set/nu_opwarmen` | `ON` / `OFF` |
| `set/stooklijn_helling` | 0.2–1.5 (par. 30) |
| `set/stooklijn_verschuiving` | −5 to +5 K, step 0.1 (par. 31) |
| `set/max_aanvoer` | 30–45 °C (par. 32) |
| `set/par7`, `set/par8` | `1` = backup heater / tank element prohibited, `0` = allowed |
| `set/par71` | `1` = automatic standby switching, `0` = manual |
| `set/par73` | `1` = anti-legionella on, `0` = off |
| `set/programma/verwarming`, `set/programma/tapwater` | e.g. `ma-vr 06:00-22:00; za,zo 08:00-23:00` (working memory) |
| `set/programma/leidend` | `loribus` / `display` |
| `set/pauze` | seconds (`0` or `uit` = stop), or `{"minuten":20}` |

Values for `par*`: `1`/`0`, `ON`/`OFF`, `true`/`false` or `{"value":1}`.

## Input

| Topic | Meaning |
|---|---|
| `invoer/elektrisch_vermogen` | heat pump power (W or kW, configurable) for the measured COP; optional meter reading in kWh on a second topic |
| `invoer/net_vermogen` | grid power from a P1 meter in W, negative = export (every 10–30 s) |
| `invoer/prijzen` | hourly or quarter-hourly prices as JSON, e.g. `[{"t":"2026-11-23T00:00","p":0.21}, …]` or `{"today":[…],"tomorrow":[…]}`, €/kWh or ct/kWh |
| `invoer/kamertemp_min`, `invoer/kamertemp_max` | coldest / warmest room in °C (optional) |

A message may be a number (`850`, `"850 W"`, `"0,85"`) or JSON (`{"power":850}`, `{"value":0.85}`).
