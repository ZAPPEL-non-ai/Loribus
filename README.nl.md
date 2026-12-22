# Loribus

**Lokaal uitlezen en bedienen van de Atlantic Loria Duo-warmtepomp, via zijn eigen RS485-bus.**
Een ESP32-S3-print die op de serviceconnector van de Loria komt, met een eigen webpagina, MQTT (met Home Assistant-discovery) en een REST-API. Geen cloud, geen gateway, geen extra software.

🇬🇧 [English version](README.md)

**▶ [Live demo](https://zappel-non-ai.github.io/Loribus/demo/)** (nepdata, draait in je browser) · **⬇ Firmware downloaden:** [`firmware/bin/`](firmware/bin/) of [Releases](../../releases) · [Aan de slag](#aan-de-slag)

![Overzicht](docs/images/overview-dark.png)

> **Niet gelieerd aan Atlantic.** Dit is een hobbyproject. Het leest de regelaar van je warmtepomp uit en schrijft, als je dat toestaat, instellingen in de EEPROM van de regelaar. Gebruik op eigen risico; zie [Veiligheid](#veiligheid).

---

## Functies

**Uitlezen**
- Live overzicht: bedrijfsfase, aanvoer/retour, debiet, tapwater, buitentemperatuur, warmtevermogen, COP (gemeten met een externe meter, of geschat)
- Installatieschema met live waarden op de leidingen: driewegklep, bijverwarming, element in het vat
- Trends: 24 uur per 5 minuten, 14 dagen 5-minuutwaarden, dagtotalen voor jaren (warmte CV/tapwater, stroom, starts, draaiuren, ontdooicycli)
- SCOP voor het stookseizoen (vanaf 1 september), de laatste 30 en de laatste 7 dagen
- Compressorstatistiek: starts, runduur, last

**Bediening** (alleen als je schrijven aanzet)
- Bedrijfsstanden, kamer- en tapwatersetpoints, "nu opwarmen"
- Weekprogramma's voor verwarming en tapwater, in het werkgeheugen (geen EEPROM-slijtage)
- Installateursinstellingen: stooklijn, max. aanvoer, par. 7/8/71/73
- Pauzes in de verwarming via de par. 36-timer (geen EEPROM-slijtage): lerende pendelrem per buitentemperatuur, dynamisch tarief, zonne-overschot
- Antilegionella-automaat: geeft het element in het vat alleen vrij rond de cyclus van vrijdag 03:00

**Diagnose**
- Foutcodes van het display (Er xx) met omschrijving en mogelijke oorzaak, in het logboek en via MQTT
- Afwijkingsdetectie: leert hoe jouw installatie normaal werkt (debiet per pompstand, warmte per % compressorlast, ontdooien per buitentemperatuur) en waarschuwt bij blijvende veranderingen, zoals een dichtslibbend vuilfilter ruim vóór Er 76 / Er 3
- Meldingen: tapwater te koud, aanvoer te warm, veel starts of ontdooicycli, klokafwijking, noodbedrijf, …
- Schrijfbewaking: elke EEPROM-schrijfactie wordt eerst gelezen, daarna teruggelezen, beperkt per pagina per dag en geteld tegen een levensduurbudget van 20 jaar
- Volglijst voor elk register, met 7-daagse trend en CSV-export

**Koppelen**
- MQTT: elke waarde retained op `loribus/<naam>`, plus `loribus/state` (JSON); opdrachten op `loribus/set/<naam>`
- MQTT-discovery voor Home Assistant, openHAB en Domoticz; werkt ook met Homey, Node-RED, ioBroker, Telegraf/InfluxDB
- REST-API voor scripts en Grafana
- Nederlands en Engels, licht en donker thema, te installeren als web-app
- Updates via de webpagina met automatisch terugvallen bij problemen

## Nog niet ondersteund

- **Koelen.** De Loria Duo kan ook koelen, maar Loribus is alleen ontworpen en getest voor verwarming en tapwater. Voor koelen is nog niets uitgewerkt: geen koelstand of koelsetpoints bij Bediening, geen koelenergie in de trends, SCOP of dagtotalen, en de meldingen en afwijkingsdetectie gaan uit van verwarmen. In koelbedrijf kunnen waarden onder "verwarming" verschijnen of ontbreken. Ideeën, registervondsten en pull requests zijn welkom.

## Schermafbeeldingen

Zie de [Engelse README](README.md#screenshots). Alle schermen zijn ook in het Nederlands beschikbaar.

## Hardware

Loribus draait op een kleine eigen print: ESP32-S3-WROOM-1-N16R8 (16 MB flash, 8 MB PSRAM), een RS485-transceiver, USB-C voor voeding en flashen, drie LED's en BOOT/RST-knoppen. Pinnen en bedrading: [hardware/README.md](hardware/README.md).

![Loribus V1.0 print](docs/images/pcb.jpg)

![3D-geprinte behuizing: dicht, en open met de print erin](docs/images/case-render.png)

Printen en monteren (Engels): [hardware/README.md → Printing the case](hardware/README.md#printing-the-case).

De Gerbers van de print en de STL-bestanden van de 3D-geprinte behuizing staan in [`hardware/`](hardware/); kant-en-klare zips hangen bij elke [release](../../releases).

### Aansluiten op de Loria

| Molex 2×3 (onder het expansievat) | Loribus |
|---|---|
| pin 3 | RS485 A |
| pin 6 | RS485 B |
| pin 4 | GND |
| pin 1 (24 V) | **niet aansluiten** |

- Voeding via USB-C (5 V).
- Er mag maar **één master** op de bus. Haal een andere RS485-gateway eerst weg.
- "Loria offline": eerst A en B omwisselen, dan het busadres controleren (standaard 1). Serieel: 19200 8N1.

Getest op een Loria Duo 6004 (R410A, 2020, hydraulische module 023010, firmware regelaar 27.33).

## Aan de slag

### 1. Flashen (eerste keer, geen installatie nodig)
1. Download `loribus_<versie>_volledig.bin` uit [`firmware/bin/`](firmware/bin/) of bij [Releases](../../releases).
2. Sluit Loribus met USB-C aan en open <https://adafruit.github.io/Adafruit_WebSerial_ESPTool/> in Chrome of Edge.
3. Baudrate 921600 → **Connect** → kies de USB JTAG/serial-poort. Lukt het niet: houd BOOT ingedrukt, druk kort RST, laat BOOT los.
4. Adres **0x0**, kies het bestand, **Program**, druk daarna één keer op RST.

Latere updates: **Systeem → Firmware bijwerken** met `loribus_<versie>_update.bin`. Instellingen en historie blijven bewaard.

### 2. Instellen
1. Loribus maakt het WiFi-netwerk **Loribus-instellen** (wachtwoord `loribus123`). Verbind; de pagina opent vanzelf, anders <http://192.168.4.1>.
2. **Instellingen**: kies je WiFi, vul MQTT in als je dat gebruikt, en **verander het wachtwoord van het noodnetwerk**. Eventueel een wachtwoord voor de webpagina.
3. Opslaan. Loribus herstart en is bereikbaar op <http://loribus.local> (of het IP-adres).

### 3. Zelf bouwen
Zie [firmware/README.md](firmware/README.md). Kort: VS Code + PlatformIO, open de map `firmware/`, **Upload** (USB) of **Build** en upload `.pio/build/loribus/firmware.bin` via de webpagina. `tools/embed_web.py` zet de map `web/` automatisch in de firmware.

## MQTT en API

Zie [docs/mqtt.md](docs/mqtt.md) voor alle onderwerpen en opdrachten en [docs/api.md](docs/api.md) voor de REST-API. Bediening via MQTT staat **standaard uit** (Instellingen → MQTT → "Bediening via MQTT toestaan").

## Veiligheid

- **EEPROM-slijtage.** Setpoints, standen en installateursparameters staan in de EEPROM van de regelaar (Atmel ATxmega128D3), die bij elke schrijfactie slijt. Loribus schrijft alleen voor functies die jij aanzet, leest eerst (niet schrijven als de waarde al klopt), beperkt het aantal per pagina per dag en toont de gebruikte levensduur. Programma's en pauzes gaan via het werkgeheugen en slijten niets.
- **Schrijven staat standaard uit** en gaat na 15 minuten vanzelf weer uit.
- **Expert** kan willekeurige woorden in het parametergebied schrijven. Een verkeerde waarde kan de Loria slecht laten regelen of in storing zetten. Noteer altijd de oude waarde. Verander de standaard-pincode (`1234`).
- **Elektrisch.** Sluit pin 1 (24 V) van de Molex-connector nooit aan. Werk alleen aan de warmtepomp met de stroom eraf.
- **Netwerk.** De webpagina en MQTT zijn bedoeld voor je thuisnetwerk. Zet Loribus niet open op internet.
- **Garantie.** Hardware van derden op je warmtepomp aansluiten kan gevolgen hebben voor de garantie.

## Met dank aan

- Protocol- en registeronderzoek: [LacsapOV/Atlantic-Loria-Modbus](https://github.com/LacsapOV/Atlantic-Loria-Modbus) – daar staat de registerlijst.
- Bibliotheken: ESPAsyncWebServer en AsyncTCP (LGPL-3.0), ArduinoJson (MIT), PubSubClient (MIT).

## Licentie

- Firmware en webpagina: [MIT](LICENSE)
- Hardware (print en behuizing): [CERN-OHL-S-2.0](hardware/LICENSE)

*Er wordt geen ondersteuning beloofd; issues en pull requests zijn welkom.*
