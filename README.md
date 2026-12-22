# Loribus

**Local monitoring and control for the Atlantic Loria Duo heat pump, over its own RS485 bus.**
An ESP32-S3 board that plugs into the Loria's service connector, with a built-in web dashboard, MQTT (with Home Assistant discovery) and a REST API. No cloud, no gateway, no extra software.

🇳🇱 [Nederlandse versie](README.nl.md)

**▶ [Live demo](https://zappel-non-ai.github.io/Loribus/demo/)** (simulated data, runs in your browser) · **⬇ Download the firmware:** [`firmware/bin/`](firmware/bin/) or [Releases](../../releases) · [Getting started](#getting-started)

![Overview](docs/images/overview-dark.png)

> **Not affiliated with Atlantic.** This is a hobby project. It reads the controller of your heat pump and, if you allow it, writes settings to the controller's EEPROM. Use it at your own risk; see [Safety](#safety).

---

## Features

**Monitoring**
- Live overview: operating phase, supply/return, flow, hot water, outdoor temperature, heat output, COP (measured with an external meter, or estimated)
- Installation diagram with live values on the pipes: three-way valve, backup heater, tank element
- Trends: 24 h at 5-minute resolution, 14 days of 5-minute data, daily totals kept for years (heat CH/DHW, electricity, starts, run hours, defrosts)
- SCOP for the season (from 1 September), the last 30 and the last 7 days
- Compressor statistics: starts, run lengths, load

**Control** (only when you switch writing on)
- Operating modes, room and hot-water setpoints, "heat hot water now"
- Weekly schedules for heating and hot water, written to working memory (no EEPROM wear)
- Installer settings: heating curve, max. supply, par. 7/8/71/73
- Heating pauses through the par. 36 timer (no EEPROM wear): anti-cycling that learns per outdoor temperature, dynamic tariff, solar surplus
- Anti-legionella helper: allows the tank element only around the Friday 03:00 cycle

**Diagnostics**
- Fault codes from the display (Er xx) with description and likely cause, in the log and on MQTT
- Anomaly detection: learns your system's normal behaviour (flow per pump setting, heat per % compressor load, defrosts per outdoor temperature) and warns about lasting changes, e.g. a clogging dirt filter well before Er 76 / Er 3
- Alerts: hot water too cold, supply too hot, many starts or defrosts, clock drift, emergency mode, …
- Write guard: every EEPROM write is read first, read back afterwards, limited per page per day and counted against a 20-year lifetime budget
- Watch list for any register, with a 7-day trend and CSV export

**Integration**
- MQTT: every value retained on `loribus/<name>`, plus `loribus/state` (JSON); commands on `loribus/set/<name>`
- Home Assistant / openHAB / Domoticz MQTT discovery; works with Homey, Node-RED, ioBroker, Telegraf/InfluxDB
- REST API for scripts and Grafana
- Dutch and English user interface, light and dark theme, installable as a web app
- OTA updates through the web page with automatic rollback

## Not supported yet

- **Cooling.** The Loria Duo can also cool, but Loribus has been designed and tested for heating and hot water only. Nothing has been worked out for cooling yet: no cooling mode or setpoints in Controls, no cooling energy in the trends, SCOP or daily totals, and the alerts and anomaly detection assume heating. In cooling mode, values may be shown under "heating" or be missing. Ideas, register findings and pull requests are welcome.

## Screenshots

| | |
|---|---|
| ![Diagram](docs/images/schema.png) | ![Trends](docs/images/trends.png) |
| **Diagram** – components and live values | **Trends** – outdoor, SCOP and anomaly detection |
| ![Controls](docs/images/controls.png) | ![System](docs/images/system.png) |
| **Controls** – modes, setpoints, schedules | **System** – fault codes, write budget, log |
| ![Smart heating](docs/images/smart-heating.png) | ![Light theme](docs/images/overview-light.png) |
| **Smart heating** – pauses and learning | **Light theme** |

<img src="docs/images/mobile.png" width="300" alt="Mobile">

*Screenshots from the built-in demo mode (simulated data).*

## Hardware

Loribus runs on a small custom board: ESP32-S3-WROOM-1-N16R8 (16 MB flash, 8 MB PSRAM), an RS485 transceiver, USB-C for power and flashing, three LEDs and BOOT/RST buttons. Pin-out and wiring: [hardware/README.md](hardware/README.md).

![Loribus V1.0 board](docs/images/pcb.jpg)

![3D-printed case: closed, and open with the board fitted](docs/images/case-render.png)

Printing and assembly: [hardware/README.md → Printing the case](hardware/README.md#printing-the-case).

Gerbers for the PCB and STL files for the 3D-printed case are in [`hardware/`](hardware/); ready-made zips are attached to each [release](../../releases).

### Connecting to the Loria

| Molex 2×3 (below the expansion vessel) | Loribus |
|---|---|
| pin 3 | RS485 A |
| pin 6 | RS485 B |
| pin 4 | GND |
| pin 1 (24 V) | **do not connect** |

- Power Loribus from USB-C (5 V).
- Only **one master** may talk on the bus. Remove any other RS485 gateway first.
- "Loria offline": swap A and B first, then check the bus address (default 1). Serial: 19200 8N1.

Tested on a Loria Duo 6004 (R410A, 2020, hydraulic module 023010, controller firmware 27.33).

## Getting started

### 1. Flash (first time, no tools needed)
1. Download `loribus_<version>_volledig.bin` from [`firmware/bin/`](firmware/bin/) or [Releases](../../releases).
2. Connect Loribus with USB-C and open <https://adafruit.github.io/Adafruit_WebSerial_ESPTool/> in Chrome or Edge.
3. Baud rate 921600 → **Connect** → choose the USB JTAG/serial port. If it won't connect: hold BOOT, tap RST, release BOOT.
4. Address **0x0**, choose the file, **Program**, then press RST once.

Later updates: **System → Firmware update** with `loribus_<version>_update.bin`. Your settings and history are kept.

### 2. Set up
1. Loribus opens a Wi-Fi network **Loribus-instellen** (password `loribus123`). Connect; the page opens by itself or go to <http://192.168.4.1>.
2. **Settings**: choose your Wi-Fi, fill in MQTT if you use it, and **change the fallback network password**. Optionally set a password for the web page.
3. Save. Loribus restarts and is reachable at <http://loribus.local> (or its IP address).

### 3. Build it yourself
See [firmware/README.md](firmware/README.md). In short: VS Code + PlatformIO, open the `firmware/` folder, **Upload** (USB) or **Build** and upload `.pio/build/loribus/firmware.bin` through the web page. `tools/embed_web.py` bakes the `web/` folder into the firmware automatically.

## MQTT and API

See [docs/mqtt.md](docs/mqtt.md) for all topics and commands, and [docs/api.md](docs/api.md) for the REST API. Topic names are Dutch (`aanvoer`, `retour`, `tapwater`, …); the docs translate each one.

Control via MQTT is **off by default** (Settings → MQTT → "Allow control via MQTT").

## Safety

- **EEPROM wear.** Setpoints, modes and installer parameters are stored in the controller's EEPROM (Atmel ATxmega128D3), which wears with every write. Loribus never writes on its own except for features you turn on, reads before writing (no write if the value is already right), limits writes per page per day and shows the lifetime used. Schedules and pauses use working memory and cause no wear.
- **Writing is off by default** and switches itself off again after 15 minutes.
- **Expert mode** can write arbitrary words in the parameter range. A wrong value can make the Loria control badly or go into a fault. Always note the old value. Change the default expert PIN (`1234`).
- **Electrical.** Never connect pin 1 (24 V) of the Molex connector. Work on the heat pump only with the power off.
- **Network.** The web page and MQTT are meant for your home network. Do not expose Loribus to the internet.
- **Warranty.** Connecting third-party hardware to your heat pump may affect your warranty.

## Credits

- Protocol and register research: [LacsapOV/Atlantic-Loria-Modbus](https://github.com/LacsapOV/Atlantic-Loria-Modbus) – the register list lives there.
- Libraries: [ESPAsyncWebServer](https://github.com/ESP32Async/ESPAsyncWebServer) and [AsyncTCP](https://github.com/ESP32Async/AsyncTCP) (LGPL-3.0), [ArduinoJson](https://github.com/bblanchon/ArduinoJson) (MIT), [PubSubClient](https://github.com/knolleary/pubsubclient) (MIT).

## License

- Firmware and web interface: [MIT](LICENSE)
- Hardware (PCB and case): [CERN-OHL-S-2.0](hardware/LICENSE)

The source code comments and the MQTT topic names are in Dutch.

*No support is promised; issues and pull requests are welcome.*
