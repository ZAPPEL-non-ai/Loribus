# REST API

All endpoints return or accept JSON unless stated otherwise. When a web password is set, the API uses the same HTTP Basic authentication (user `admin` if no user name is set).

| Method | Endpoint | Description |
|---|---|---|
| GET | `/api/v1/state` | everything as JSON (values, derived data, alerts, SCOP, fault code, anomaly state) |
| GET | `/api/v1/registers` | register list with values and raw bytes |
| GET | `/api/v1/ctl` | modes, setpoints, weekly schedules, clock |
| POST | `/api/v1/ctl` | `{"action":"write","key":"kamer"\|"kamer_eco"\|"modus_cv"\|…,"value":…}` |
| | | `{"action":"heat_now"}` / `{"action":"heat_stop"}` / `{"action":"refresh"}` |
| | | `{"action":"pause","value":seconds}` (0 = stop), `{"action":"pause_learn_reset"}` |
| | | `{"action":"prog_write","blk":"cv"\|"sww","text":"ma-vr 06:00-22:00"}`, `{"action":"prog_lead","lead":0\|1}` |
| GET | `/api/v1/slim` | price plan, inputs and today's figures |
| GET | `/api/v1/writes` | EEPROM writes today and lifetime used |
| POST | `/api/v1/anomaly` | `{"action":"relearn"}` – restart anomaly learning (14 days) |
| GET | `/api/v1/history/today` | running totals for today |
| GET | `/api/v1/history/days.csv` | all daily totals (CSV, `;` separated, decimal comma) |
| GET | `/api/v1/history/days` | same, binary (48 bytes per day, little-endian) |
| GET | `/api/v1/history/recent.csv` | 14 days of 5-minute values |
| GET | `/api/v1/config` | settings (passwords as `********`) |
| POST | `/api/v1/config` | e.g. `{"mqtt_host":"…"}`, `{"anom_on":false}` |
| POST | `/api/v1/write` | `{"enabled":true}` – allow writing to the Loria (auto-off after 15 min) |
| POST | `/api/v1/read` | `{"code":"C4178F"}` – single read; result via `GET /api/v1/read` |
| GET | `/api/v1/log` | log |
| POST | `/api/v1/restart` | `{}` |
| POST | `/api/v1/update` | `firmware.bin` (multipart) – OTA update with rollback |

Static: `/storingen.json` (fault code table, NL/EN), `/log_en.json` (English log templates).
