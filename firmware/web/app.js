/* Engelse vertalingen (sleutel = Nederlandse tekst). Ontbreekt een sleutel, dan blijft de tekst Nederlands. */
window.LORIBUS_EN = {
  // ---- tabbladen en koppen
  'Overzicht': 'Overview', 'Trends': 'Trends', 'Registers': 'Registers', 'Instellingen': 'Settings', 'Systeem': 'System',
  'Loria Duo · RS485': 'Loria Duo · RS485', 'Bedrijfsfase': 'Operating phase', 'Meldingen': 'Alerts',
  'Aanvoer': 'Supply', 'Retour': 'Return', 'Tapwater': 'Hot water', 'Buiten': 'Outdoor', 'Debiet': 'Flow',
  'Warmte nu': 'Heat now', 'COP': 'COP', 'Vandaag': 'Today', 'doel': 'target', 'ΔT': 'ΔT', 'setpoint': 'setpoint',
  'buitenunit': 'outdoor unit', 'pomp': 'pump', 'elektrisch': 'electric', 'momentaan': 'instantaneous',
  'Laatste 24 uur': 'Last 24 hours', '5-minuutwaarden': '5-minute values', 'Warmte en verbruik, 30 dagen': 'Heat and consumption, 30 days',
  'meer in Trends': 'more in Trends', 'Bediening': 'Controls', "Status-LED's": 'Status LEDs',
  'Schrijven naar Loria toestaan': 'Allow writing to Loria',
  'Staat na elke herstart uit en gaat na 15 minuten vanzelf uit.': 'Off after every restart and switches itself off after 15 minutes.',
  'Kamersetpoint': 'Room setpoint', 'Instellen': 'Set',
  // ---- trends
  'Warmte per dag': 'Heat per day', '30 dagen': '30 days', '90 dagen': '90 days', 'Per maand': 'Per month', 'Per jaar': 'Per year',
  'Warmte (CV + tapwater)': 'Heat (heating + hot water)', 'Elektrisch verbruik': 'Electricity use', 'Buitentemperatuur': 'Outdoor temperature',
  'Compressorstarts': 'Compressor starts', 'Draaiuren compressor': 'Compressor run hours', 'Ontdooicycli': 'Defrost cycles',
  'Nog geen dagtotalen': 'No daily totals yet',
  'Loribus sluit elke dag om middernacht af en bewaart dan warmte, verbruik, buitentemperatuur en compressorstarts. Na de eerste nacht staat hier de eerste staaf; de opslag is genoeg voor meer dan 100 jaar.':
    'Loribus closes each day at midnight and stores heat, consumption, outdoor temperature and compressor starts. After the first night the first bar appears here; storage lasts more than 100 years.',
  'Vergelijk jaren per maand': 'Compare years by month', 'warmte in kWh': 'heat in kWh', 'Detail': 'Detail',
  '8 uur': '8 hours', '24 uur': '24 hours', '3 dagen': '3 days', '7 dagen': '7 days', '14 dagen': '14 days', 'Vermogen': 'Power',
  'Stooklijn': 'Heating curve', 'aanvoer tegen buitentemperatuur, alleen verwarmen': 'supply vs. outdoor temperature, heating only',
  'Dagtotalen downloaden (CSV)': 'Download daily totals (CSV)',
  'dag': 'day', 'maand': 'month', 'jaar': 'year',
  'Warmte per {0}': 'Heat per {0}', 'Elektrisch verbruik per {0}': 'Electricity use per {0}', 'COP per {0}': 'COP per {0}',
  'Buitentemperatuur per {0}': 'Outdoor temperature per {0}', 'Compressorstarts per {0}': 'Compressor starts per {0}',
  'Draaiuren per {0}': 'Run hours per {0}', 'Ontdooicycli per {0}': 'Defrost cycles per {0}', 'Overzicht per {0}': 'Summary per {0}',
  'CV': 'Heating', 'Buiten gem.': 'Outdoor avg.', 'Buiten min.': 'Outdoor min.', 'Elektrisch': 'Electric', 'Gemiddeld': 'Average',
  'Max': 'Max', 'Min': 'Min', 'Starts': 'Starts', 'Compressor totaal': 'Compressor total', 'waarvan tapwater': 'of which hot water',
  'Warmte': 'Heat', 'Warmte CV': 'Heat (heating)', 'Warmte tapwater': 'Heat (hot water)', 'CV kWh': 'Heating kWh', 'Aanvoerdoel': 'Supply target',
  '≈ = geschat: warmte ÷ geschatte COP zolang de compressor draait (ontdooien met het laatste vermogen), plus het element volgens de teller van de Loria. Zonder standby en pomp bij stilstand; onzekerheid grofweg ± 15 %. Zonder ≈ = gemeten met de stroommeting via MQTT (minstens 90 % van de draaiminuten).': '≈ = estimated: heat ÷ estimated COP while the compressor runs (defrost with the last power), plus the element from the Loria counter. Excludes standby and the pump at rest; uncertainty roughly ± 15 %. Without ≈ = measured by the MQTT power meter (at least 90 % of run minutes).',
  'Tapw. kWh': 'DHW kWh', 'Warmte kWh': 'Heat kWh', 'Elektr. kWh': 'Elec. kWh', 'Buiten °C': 'Outdoor °C', 'Draaiuren': 'Run hours', 'Totaal': 'Total',
  'uur': 'h', 'keer': 'times',
  '{0} ({1} dagen)': '{0} ({1} days)', '{0} {1} ({2} dagen)': '{0} {1} ({2} days)', ' (tot nu)': ' (so far)',
  '30 dagen: {0} kWh warmte': '30 days: {0} kWh heat', ', {0} kWh elektrisch, COP {1}': ', {0} kWh electric, COP {1}',
  'Na de eerste nacht verschijnt hier de eerste dag.': 'The first day appears here after the first night.',
  '{0} van de 14 dagen gevuld. Lichte band = tapwaterbedrijf.': '{0} of 14 days filled. Light band = hot-water mode.',
  'Nog geen 5-minuutwaarden: de eerste verschijnt binnen 5 minuten nadat de tijd bekend is.': 'No 5-minute values yet: the first appears within 5 minutes once the time is known.',
  'Nog geen gegevens': 'No data yet', 'Dagtotalen laden mislukt: ': 'Loading daily totals failed: ',
  // ---- stooklijn
  '°C buiten': '°C outdoor', '°C aanvoer': '°C supply', 'Gemeten aanvoer': 'Measured supply', 'Aanvoerdoel Loria': 'Loria supply target',
  'Lijn door metingen': 'Fit through measurements', 'Lijn door aanvoerdoel': 'Fit through supply target', 'Metingen': 'Measurements',
  '{0} × 5 min verwarmen, buiten {1} tot {2} °C': '{0} × 5 min heating, outdoor {1} to {2} °C', 'Gemeten lijn': 'Measured curve',
  'aanvoer stijgt {0} K per graad kouder · bij 0 °C {1} · bij −10 °C {2} · bij 15 °C {3}': 'supply rises {0} K per degree colder · at 0 °C {1} · at −10 °C {2} · at 15 °C {3}',
  'Doel van de Loria': 'Loria target', '{0} K per graad · bij 0 °C {1} · bij −10 °C {2}': '{0} K per degree · at 0 °C {1} · at −10 °C {2}',
  'Gewenste kamer': 'Room setpoint',
  'Nog te weinig metingen tijdens verwarmen (minimaal 20 punten van 5 minuten nodig).': 'Not enough measurements during heating yet (at least 20 five-minute points needed).',
  'Steiler (meer K per graad) = warmer stoken als het kouder wordt; dat stel je in met helling (par. 30). Een lijn die overal te hoog of te laag ligt, schuif je met de verschuiving (par. 31). Met 14 dagen gegevens zie je alleen het temperatuurbereik van die dagen.':
    'Steeper (more K per degree) = hotter supply as it gets colder; set this with the slope (par. 30). A curve that is too high or too low everywhere is shifted with the offset (par. 31). With 14 days of data you only see the temperature range of those days.',
  // ---- registers
  'Uitgelezen registers': 'Registers read', 'Register eenmalig lezen': 'Read a register once',
  'Stuurt één vraag met functie 0x41. Alleen lezen; dit verandert niets aan de Loria.': 'Sends a single request with function 0x41. Read only; this changes nothing on the Loria.',
  'Lezen': 'Read', 'Volglijst': 'Watch list',
  'Extra codes die elke ronde worden meegelezen, één per regel (max. 32). Handig om onbekende registers te volgen.': 'Extra codes read every round, one per line (max. 32). Handy for following unknown registers.',
  'Opslaan': 'Save', 'Opname': 'Recording',
  'Schrijft elke ronde alle registers (waarde en ruwe bytes) plus de volglijst naar een CSV op Loribus, tot 4 MB. Een notitie ("display Info 7 = 0,28") komt als regel tussen de metingen.':
    'Writes all registers (value and raw bytes) plus the watch list to a CSV on Loribus every round, up to 4 MB. A note ("display Info 7 = 0.28") is added as a line between the measurements.',
  'Start': 'Start', 'Stop': 'Stop', 'Downloaden': 'Download', 'Wissen': 'Clear', 'Toevoegen': 'Add',
  'Notitie bij deze meting': 'Note for this measurement', 'Notitie': 'Note', 'Registercode': 'Register code',
  'Grootheid': 'Quantity', 'Waarde': 'Value', 'Ruw': 'Raw', 'Leeftijd': 'Age', 'OK / fout': 'OK / error', 'Zekerheid': 'Confidence',
  'functie 0x41 · elke {0} s': 'function 0x41 · every {0} s', 'fout {0}': 'error {0}', 'geen antwoord': 'no answer',
  'opname loopt · {0} kB': 'recording · {0} kB', 'gestopt · {0} kB': 'stopped · {0} kB', 'Bezig…': 'Busy…',
  'Foutcode {0} (register bestaat niet of niet leesbaar)': 'Error code {0} (register does not exist or is not readable)', 'Geen antwoord': 'No answer',
  '"{0}" is geen geldige code (3 bytes hex)': '"{0}" is not a valid code (3 bytes hex)',
  'Volglijst opgeslagen; de waarden komen na de volgende ronde.': 'Watch list saved; values appear after the next round.',
  'Opname gestart': 'Recording started', 'Opname gestopt': 'Recording stopped', 'Opname gewist': 'Recording cleared',
  'Zeker wissen?': 'Really clear?', 'Notitie toegevoegd': 'Note added',
  // ---- instellingen
  'Netwerk': 'Network', 'Zoeken': 'Search', 'Zoeken…': 'Searching…', 'Wachtwoord': 'Password', 'Apparaatnaam': 'Device name',
  'Adres wordt http://naam.local': 'Address becomes http://name.local', 'Wachtwoord noodnetwerk': 'Fallback network password',
  'Netwerk "Loribus-instellen" als WiFi niet lukt': 'Network "Loribus-instellen" when WiFi fails', 'MQTT gebruiken': 'Use MQTT',
  'Broker (IP of naam)': 'Broker (IP or name)', 'Poort': 'Port', 'Gebruiker': 'User', 'Topic-voorvoegsel': 'Topic prefix',
  'Automatisch aanmelden (Home Assistant, openHAB, Domoticz)': 'Auto-discovery (Home Assistant, openHAB, Domoticz)',
  'Discovery-voorvoegsel': 'Discovery prefix', 'Standaard homeassistant; ook voor openHAB en Domoticz': 'Default homeassistant; also for openHAB and Domoticz',
  'Gaan naar MQTT (loribus/melding) en staan op het overzicht. 0 = uit.': 'Sent to MQTT (loribus/melding) and shown on the overview. 0 = off.',
  'Loria offline langer dan (min)': 'Loria offline longer than (min)', 'Tapwater 30 min onder (°C)': 'Hot water below (°C) for 30 min',
  'Compressorstarts per dag meer dan': 'Compressor starts per day more than',
  'Ontdooicycli per dag meer dan': 'Defrost cycles per day more than', "LED's": 'LEDs',
  "Nachtstand: LED's uit in deze periode": 'Night mode: LEDs off during this period', 'Van': 'From', 'Tot': 'To',
  'Loria': 'Loria', 'Modbus-adres': 'Modbus address', 'Leesinterval (s)': 'Poll interval (s)', 'Beveiliging webpagina': 'Web page security',
  'Leeg = geen wachtwoord. Aanrader zodra schrijven gebruikt wordt.': 'Empty = no password. Recommended once writing is used.',
  'Tijd': 'Time', 'Tijdzone (POSIX)': 'Time zone (POSIX)', 'Nederland: CET-1CEST,M3.5.0,M10.5.0/3': 'Netherlands: CET-1CEST,M3.5.0,M10.5.0/3', 'NTP-server': 'NTP server',
  'Opslaan…': 'Saving…', 'Opgeslagen.': 'Saved.', 'Opgeslagen. Loribus herstart en is over ongeveer 15 s terug.': 'Saved. Loribus restarts and is back in about 15 s.',
  'Niet opgeslagen: ': 'Not saved: ', 'Instellingen laden mislukt: ': 'Loading settings failed: ',
  // ---- systeem
  'Apparaat': 'Device', 'Loria-bus': 'Loria bus', 'Logboek': 'Log', 'volgen': 'follow', 'Firmware bijwerken': 'Update firmware',
  'Kies': 'Choose', 'uit': 'off', '. Instellingen en historie blijven bewaard.': '. Settings and history are kept.', 'Uploaden': 'Upload',
  'Gegevens': 'Data', 'Dagtotalen (CSV)': 'Daily totals (CSV)', '5-minuutwaarden (CSV)': '5-minute values (CSV)', 'Toestand (JSON)': 'State (JSON)',
  'Herstarten': 'Restart', 'Loribus herstarten': 'Restart Loribus', 'Firmwarebestand': 'Firmware file',
  'Firmware': 'Firmware', 'Firmware Loria': 'Loria firmware', 'Actief sinds': 'Uptime', 'IP-adres': 'IP address', 'WiFi': 'WiFi', 'MQTT': 'MQTT', 'USB-spanning': 'USB voltage',
  'Vrij geheugen': 'Free memory', 'Dagtotalen bewaard': 'Daily totals stored', 'Totaal warmte': 'Total heat', 'Totaal elektrisch': 'Total electric',
  'Status': 'Status', 'Vragen': 'Requests', 'Geldige antwoorden': 'Valid answers', 'CRC-fouten': 'CRC errors',
  'Foutcodes van Loria': 'Error codes from Loria', 'Rondes': 'Rounds', 'Adres': 'Address', 'Instelling': 'Setting',
  '{0} d {1} u {2} min': '{0} d {1} h {2} min', '{0} kB intern, {1} kB PSRAM': '{0} kB internal, {1} kB PSRAM',
  'CV {0} kWh, tapwater {1} kWh': 'heating {0} kWh, hot water {1} kWh', 'noodnetwerk actief': 'fallback network active',
  'verbonden': 'connected', 'niet verbonden': 'not connected', ', discovery aan': ', discovery on',
  'goedgekeurd': 'approved', 'op proef': 'on trial',
  'Kies eerst een firmware.bin.': 'Choose a firmware.bin first.', 'Kies het bestand': 'Choose the file', 'uit de map': 'from the folder', 'van de zip. Instellingen en historie blijven bewaard.': 'of the zip. Settings and history are kept.', 'In de demo wordt niets geüpload.': 'Nothing is uploaded in the demo.',
  'Klaar. Loribus herstart; de pagina laadt over 20 s opnieuw.': 'Done. Loribus restarts; the page reloads in 20 s.', 'Mislukt: ': 'Failed: ',
  'Upload afgebroken bij {0} %. Controleer de wifi-verbinding en probeer opnieuw.': 'Upload aborted at {0} %. Check the WiFi connection and try again.', 'Uploaden…': 'Uploading…', 'Klik nogmaals om te herstarten': 'Click again to restart',
  'Loribus herstart…': 'Loribus is restarting…', 'In de demo zijn er geen bestanden om te downloaden.': 'There are no files to download in the demo.',
  // ---- status en chips
  'Geen verbinding met Loribus': 'No connection to Loribus', 'Noodnetwerk': 'Fallback network', 'MQTT weg': 'MQTT down', 'MQTT uit': 'MQTT off',
  'Tijd onbekend': 'Time unknown', 'tijd onbekend': 'time unknown', 'Schrijven aan ({0} min)': 'Writing on ({0} min)', 'Opname loopt': 'Recording',
  '1 melding': '1 alert', '{0} meldingen': '{0} alerts', 'Geen verbinding met de Loria': 'No connection to the Loria',
  'Pauze nog {0} min': 'Pause {0} min left', 'uit (hielp niet)': 'off (did not help)', '{0}× geen effect': '{0}× no effect', 'Nog niets geleerd.': 'Nothing learned yet.',
  'Nu: de run na een pauze wordt gemeten.': 'Now: the run after a pause is being measured.', 'Geleerde pauzes wissen': 'Clear learned pauses', 'Geleerde pauzes gewist.': 'Learned pauses cleared.', 'Zeker wissen?': 'Really clear?', 'duur': 'expensive', 'goedkoop': 'cheap', '{0} uur bekend': '{0} hours known',
  'nog geen prijzen op loribus/invoer/prijzen': 'no prices on loribus/invoer/prijzen yet', 'aan (set/pauze werkt)': 'on (set/pauze works)', 'Pauzes': 'Pauses',
  'automatisch {0} min': 'automatic {0} min', '{0} kWh in dure uren': '{0} kWh in expensive hours',
  'door de Loria, par. 36': 'by the Loria, par. 36', 'Par. 36 staat op 0: pauzes zijn niet mogelijk.': 'Par. 36 is 0: pauses are not possible.', 'Geen pauze.': 'No pause.',
  'pendelrem': 'anti-cycling', 'dure uren': 'expensive hours', 'zonnestroom': 'solar power', 'Aan: {0}.': 'On: {0}.', 'Uit.': 'Off.',
  'Vandaag {0} pauzes, automatisch {1} min.': 'Today {0} pauses, automatic {1} min.', 'Laatste: {0}.': 'Last: {0}.', 'Storing: de Loria nam de pauze niet over.': 'Fault: the Loria did not accept the pause.',
  'Pauze: 1–240 minuten.': 'Pause: 1–240 minutes.', 'Pauze van {0} min gestart.': 'Pause of {0} min started.', 'Pauze gestopt.': 'Pause stopped.', 'handmatig': 'manual',
  'Compressor draait': 'Compressor running', 'Compressor uit': 'Compressor off', 'Ontdooien': 'Defrosting', 'Loria-klok {0}': 'Loria clock {0}',
  'onbekend': 'unknown', 
  'CV {0} · tapw. {1} · {2} starts · {3}× ontdooid': 'heating {0} · DHW {1} · {2} starts · {3}× defrost',
  'Staat AAN, gaat over {0} min vanzelf uit.': 'ON, switches off by itself in {0} min.',
  // ---- teksten van Loribus zelf (fase, meldingen, registers)
  'Rust': 'Idle', 'CV voorbereiden': 'Preparing heating', 'Verwarmen': 'Heating', 'Tapwater voorbereiden': 'Preparing hot water',
  'Tapwater verwarmen': 'Heating hot water', 'Onbekend': 'Unknown',
  'Loria reageert niet': 'Loria not responding', 'Tapwater te koud': 'Hot water too cold', 'Veel compressorstarts': 'Many compressor starts',
  'Veel ontdooicycli': 'Many defrost cycles', 'Aanvoer te warm': 'Supply too hot', 'Firmware teruggevallen': 'Firmware rolled back',
  'Aanvoertemperatuur': 'Supply temperature', 'Retourtemperatuur': 'Return temperature', 'Tapwatertemperatuur': 'Hot water temperature',
  'Gewenste aanvoertemperatuur': 'Requested supply temperature', 'Actief aanvoerdoel': 'Active supply target', 'Bedrijfsfase (code)': 'Operating phase (code)',
  'Warmte CV vandaag (Loria)': 'Heat heating today (Loria)', 'Warmte tapwater vandaag (Loria)': 'Heat hot water today (Loria)',
  'Buitenunit luchttemperatuur': 'Outdoor unit air temperature', 'Gewenste kamertemperatuur': 'Requested room temperature',
  'Gemeten kamertemperatuur': 'Measured room temperature', 'Tapwater-setpoint': 'Hot water setpoint', 'Circulatiepomp snelheid': 'Circulation pump speed',
  'Klok Loria': 'Loria clock', 'Max. aanvoertemperatuur (par. 32)': 'Max. supply temperature (par. 32)',
  'Zeker (Info 1)': 'Certain (Info 1)', 'Zeker (Info 2)': 'Certain (Info 2)', 'Zeker (Info 3)': 'Certain (Info 3)', 'Zeker (Info 4)': 'Certain (Info 4)',
  'Zeker (Info 5)': 'Certain (Info 5)', 'Zeker (Info 6)': 'Certain (Info 6)', 'Zeker (Info 11)': 'Certain (Info 11)', 'Zeker (kopie Info 4)': 'Certain (copy of Info 4)',
  'Waargenomen': 'Observed', 'Voorlopig': 'Provisional', 'Gecorreleerd': 'Correlated', 'Gecorreleerd 6004': 'Correlated 6004',
  'Waarschijnlijk': 'Probable', 'Alleen met kamervoeler': 'Only with room sensor', 'Getest 6008': 'Tested 6008', 'Getest 6004 (par. 70)': 'Tested 6004 (par. 70)',
  // ---- attributen
  'Periode': 'Period', 'Jaar': 'Year', 'Taal': 'Language',
  // ---- 1.3.0
  'Weergave': 'Display', 'Taal van de webpagina': 'Language of the web page', 'Wordt in deze browser onthouden; geldt niet voor MQTT en het logboek.': 'Remembered in this browser; does not apply to MQTT and the log.', 'Licht': 'Light', 'Donker': 'Dark',
  'Licht (nogmaals klikken = volg apparaat)': 'Light (click again = follow device)', 'Donker (nogmaals klikken = volg apparaat)': 'Dark (click again = follow device)',
  'Verwarming': 'Heating', 'Schema warmtepomp': 'Heat pump diagram', 'debiet × ΔT': 'flow × ΔT', 'gisteren {0}': 'yesterday {0}', 'kamer {0}': 'room {0}', 'ontdooien: warmte uit het water': 'defrosting: heat taken from the water',
  'gemiddeld': 'average', 'Bijverwarming aan': 'Backup heater on', 'Boost tapwater': 'Hot water boost', 'Noodbedrijf': 'Emergency mode',
  'volgens de Loria {0} kW': 'according to the Loria {0} kW', ' · bijverw. {0} kWh': ' · backup {0} kWh', ' Gemeten in de kamer: {0}.': ' Measured in the room: {0}.', ' Let op: comfort staat hoger dan 22 °C.': ' Note: comfort is set above 22 °C.',
  'Klok Loria': 'Loria clock', ' · gelijk met Loribus': ' · in sync with Loribus', ' · loopt {0} min voor': ' · {0} min fast', ' · loopt {0} min achter': ' · {0} min slow',
  'Kamersetpoint moet tussen 18 en 22 °C liggen.': 'Room setpoint must be between 18 and 22 °C.',
  'Instellingen onderzoeken (05-codes)': 'Investigate settings (05 codes)', '{0} codes toegevoegd; klik op Opslaan om ze te volgen.': '{0} codes added; click Save to follow them.',
  '"Instellingen onderzoeken" zet de 05-codes uit de registeranalyse in de volglijst. Verander daarna één parameter op het display en kijk welke waarde meebeweegt. Alleen lezen.':
    '"Investigate settings" puts the 05 codes from the register analysis in the watch list. Then change one parameter on the display and see which value follows. Read only.',
  'Elektrische bijverwarming': 'Electric backup heater', 'Noodbedrijf actief': 'Emergency mode active',
  'parameter 97 staat aan; verwarmen gaat via het elektrische element': 'parameter 97 is on; heating runs on the electric element',
  'Buitentemperatuur gemiddeld (ca. 8 uur)': 'Outdoor temperature average (approx. 8 hours)', 'Compressor aan/uit (3 = aan)': 'Compressor on/off (3 = on)',
  'Compressorstarts (teller Loria)': 'Compressor starts (Loria counter)', 'Warmteafgifte CV (Loria)': 'Heat output heating (Loria)', 'Warmteafgifte tapwater (Loria)': 'Heat output hot water (Loria)',
  'Koudemiddel plaatwisselaar': 'Refrigerant plate heat exchanger', 'Elektrische bijverwarming (83 = aan)': 'Electric backup heater (83 = on)',
  'Bijverwarming vandaag (hele 0,1 kWh)': 'Backup heater today (whole 0.1 kWh)', 'Bijverwarming vandaag (honderdsten)': 'Backup heater today (hundredths)',
  'Tapwater-setpoint (actief)': 'Hot water setpoint (active)', 'Boost tapwater (par. 95)': 'Hot water boost (par. 95)', 'Noodbedrijf (par. 97)': 'Emergency mode (par. 97)',
  'Datum Loria: jaar': 'Loria date: year', 'Datum Loria: maand en dag': 'Loria date: month and day', 'Weekdag Loria (1 = maandag)': 'Loria weekday (1 = Monday)',
  'Sterk': 'Strong', 'Bevestigd': 'Confirmed', 'Bevestigd 6004 en 6008': 'Confirmed 6004 and 6008',
  'Blauw brandt 1 seconde bij elke leesronde, rood knippert bij een storing.': 'Blue lights for 1 second on every read cycle, red blinks on a fault.',
  'COP en stroomverbruik': 'COP and power consumption', 'COP berekenen': 'Calculate COP', 'Topic vermogen': 'Power topic', 'Eenheid vermogen': 'Power unit',
  'Topic meterstand (kWh, optioneel)': 'Meter reading topic (kWh, optional)',
  'De Loria meet zelf geen stroom. Publiceer het vermogen van een aparte kWh-meter op de groep van de warmtepomp via MQTT naar Loribus, vanuit je smart-home-systeem (Home Assistant, Homey, openHAB, Domoticz), Node-RED of de meter zelf. Dan berekent Loribus de COP en het verbruik per dag. Staat dit uit, dan verdwijnen COP en elektrisch verbruik van de pagina.':
    'The Loria does not measure electricity itself. Publish the power of a separate kWh meter on the heat pump circuit to Loribus over MQTT, from your smart-home system (Home Assistant, Homey, openHAB, Domoticz), Node-RED or the meter itself. Loribus then calculates the COP and the daily consumption. If this is off, COP and electricity disappear from the page.',
  'Actueel vermogen van de warmtepomp. Bericht mag een getal zijn (850) of JSON ({"power": 850}).': 'Current power of the heat pump. The message can be a number (850) or JSON ({"power": 850}).',
  'Nauwkeuriger voor het verbruik per dag. Alleen een tussenmeter van de warmtepomp, niet de slimme meter van het hele huis.': 'More accurate for daily consumption. Only a sub-meter for the heat pump, not the smart meter of the whole house.',
  'wacht op stroomgegevens': 'waiting for power data',
  'Uit: COP en elektrisch verbruik worden niet getoond.': 'Off: COP and electricity use are not shown.',
  'Aan, maar MQTT staat uit. Zet MQTT aan om stroomgegevens te ontvangen.': 'On, but MQTT is off. Turn on MQTT to receive power data.',
  'Aan. Wacht op stroomgegevens via MQTT…': 'On. Waiting for power data via MQTT…',
  'Aan. Ontvangt vermogen ({0} W); verbruik wordt uit het vermogen berekend.': 'On. Receiving power ({0} W); consumption is calculated from the power.',
  'Aan. Ontvangt meterstand en vermogen via MQTT.': 'On. Receiving meter reading and power via MQTT.',
  'Opslaan en herstart nodig om dit toe te passen.': 'Save (restart needed) to apply this.',
  "Expert: waarde schrijven": "Expert: write a value",
  "vergrendeld": "locked",
  "ontgrendeld": "unlocked",
  "Code": "Code",
  "Ontgrendelen": "Unlock",
  "Gebied": "Area",
  "Adres (hex)": "Address (hex)",
  "Waarde (dec of 0x…)": "Value (dec or 0x…)",
  "Toch schrijven als de waarde gelijk is (test)": "Write anyway if the value is equal (test)",
  "Lees en vergelijk": "Read and compare",
  "Bevestig: schrijven": "Confirm: write",
  "Annuleren": "Cancel",
  "Logboek (CSV)": "Log (CSV)",
  "Vergrendelen": "Lock",
  "\"Schrijven naar Loria toestaan\" staat uit (Overzicht → Bediening). Lezen en vergelijken kan wel; schrijven pas als die aan staat.": "\"Allow writing to Loria\" is off (Overview → Controls). Reading and comparing works; writing only once it is on.",
  "{0}: huidige waarde lezen…": "{0}: reading current value…",
  "{0}\\n  nu:    {1} ({2})\\n  nieuw: {3} ({4})\\n{5}": "{0}\\n  now:   {1} ({2})\\n  new:   {3} ({4})\\n{5}",
  "Gelijk: alleen met \"toch schrijven\".": "Equal: only with \"write anyway\".",
  "{0}: schrijven en teruglezen…": "{0}: writing and reading back…",
  "{0}\\n  oud:    {1} ({2})\\n  nieuw:  {3} ({4})\\n  echo:   {5} → {6}\\n  terug:  {7}\\n  resultaat: {8}": "{0}\\n  old:    {1} ({2})\\n  new:    {3} ({4})\\n  echo:   {5} → {6}\\n  back:   {7}\\n  result: {8}",
  "gelijk": "equal",
  "wijkt af": "differs",
  "Gelijk aan de huidige waarde.": "Equal to the current value.",
  "Controleer en bevestig.": "Check and confirm.",
  "Teruggelezen waarde klopt.": "Read-back value matches.",
  "Teruggelezen waarde wijkt af.": "Read-back value differs.",
  "Teruglezen mislukt.": "Read-back failed.",
  "Lezen gaf een foutcode; adres niet leesbaar.": "Reading gave an error code; address not readable.",
  "Geen antwoord bij het lezen.": "No answer when reading.",
  "Geheugendump en scan": "Memory dump and scan",
  "Leest adresbereiken van de Loria uit met functie 0x41 (alleen lezen) en bewaart ze als CSV op Loribus. Bij elke waarde staat de toestand van de warmtepomp (uit, cv, tw, ontd) en de compressorlast. Met \"Daarna doorlopend herhalen\" leest Loribus na het ontdekken steeds alleen de adressen die antwoordden opnieuw, zodat je per adres ziet wat er verandert bij uit, verwarmen, tapwater en ontdooien. De gewone metingen en de volglijst gaan altijd voor.": "Reads address ranges of the Loria with function 0x41 (read only) and stores them as CSV on Loribus. Each value carries the heat pump state (off, heating, DHW, defrost) and the compressor load. With \"Then repeat continuously\" Loribus, after discovering, keeps re-reading only the addresses that answered, so you see per address what changes when off, heating, heating water and defrosting. Normal readings and the watch list always go first.",
  "Instelling zoeken: dump 87 F100–FFFF twee keer met notities \"rust 1\" en \"rust 2\", verander één parameter op het display, dump opnieuw en vergelijk hieronder.": "Finding a setting: dump 87 F100–FFFF twice with notes \"rest 1\" and \"rest 2\", change one parameter on the display, dump again and compare below.",
  "Registers zoeken (C-gebieden): zet \"Alleen adressen die antwoorden opslaan\" aan en scan het hele gebied met stap 1, bijvoorbeeld": "Finding registers (C areas): tick \"Only store addresses that answer\" and scan the whole area with step 1, for example",
  "Meebewegende waarden zoeken: zet ook \"Daarna doorlopend herhalen\" aan en laat de scan een dag lopen. Kijk in het scanoverzicht welke adressen per toestand verschillen.": "Finding values that move along: also tick \"Then repeat continuously\" and let the scan run for a day. See in the scan overview which addresses differ per state.",
  "Stuur de CSV-bestanden naar de analyse-chat.": "Send the CSV files to the analysis chat.",
  "Reeksen (één per regel: gebied start eind stap, max. 8)": "Ranges (one per line: area start end step, max. 8)",
  " Alleen adressen die antwoorden opslaan (foutantwoorden alleen tellen)": " Only store addresses that answer (only count error replies)",
  " Daarna doorlopend herhalen (alleen de gevonden adressen)": " Then repeat continuously (only the addresses found)",
  "Herhaal elke (min)": "Repeat every (min)",
  "Stop na (uur)": "Stop after (hours)",
  "Scanoverzicht per toestand": "Scan overview per state",
  " Alleen adressen die veranderen": " Only addresses that change",
  "Overzicht tonen": "Show overview",
  "Geef minstens één reeks.": "Give at least one range.",
  "Maximaal 8 reeksen.": "At most 8 ranges.",
  "Regel {0}: schrijf gebied start eind stap, bijv. C4 0000 FFFF 1.": "Line {0}: write area start end step, e.g. C4 0000 FFFF 1.",
  "Regel {0}: het eindadres ligt voor het startadres.": "Line {0}: the end address comes before the start address.",
  "Regel {0} overlapt regel {1}.": "Line {0} overlaps line {1}.",
  " Let op: in de C-gebieden staan losse codes op even én oneven adressen (bijv. C4 77 79). Met stap 2 vanaf een even adres mis je de oneven; gebruik stap 1.": " Note: the C areas hold single codes on even and odd addresses (e.g. C4 77 79). With step 2 from an even address you miss the odd ones; use step 1.",
  " Gebied 87 is alleen leesbaar in 8000–87FF en F100–FFFF; daarbuiten geeft de Loria foutcode C1 02.": " Area 87 is only readable in 8000–87FF and F100–FFFF; elsewhere the Loria returns error code C1 02.",
  "{0} reeks(en), {1} vragen, ongeveer {2}.": "{0} range(s), {1} requests, about {2}.",
  " Daarna elke {0} min de gevonden adressen opnieuw, tot {1} uur na de start of tot Stop.": " Then the addresses found again every {0} min, until {1} hours after the start or until Stop.",
  "Start scan": "Start scan",
  "Lang: klik nog eens om te starten": "Long: click again to start",
  "Scan gestart.": "Scan started.",
  "stilstand": "off",
  "verwarmen": "heating",
  "tapwater": "DHW",
  "ontdooien": "defrost",
  " · warmtepomp: {0}": " · heat pump: {0}",
  "Ontdekken, reeks {0}/{1}: {2} {3} · {4} van {5} · {6} fouten · nog ongeveer {7}": "Discovering, range {0}/{1}: {2} {3} · {4} of {5} · {6} errors · about {7} left",
  " · {0} gevonden": " · {0} found",
  "Herhalen, ronde {0}: {1} van {2} adressen": "Repeating, round {0}: {1} of {2} addresses",
  "Herhalen: {0} adressen, {1} rondes klaar, volgende over {2} · stopt over {3}": "Repeating: {0} addresses, {1} rounds done, next in {2} · stops in {3}",
  "Laatste: {0}": "Last: {0}",
  "herhalen": "repeating",
  "overzicht": "overview",
  "Nog geen scanoverzicht. Start een scan met \"Daarna doorlopend herhalen\".": "No scan overview yet. Start a scan with \"Then repeat continuously\".",
  "{0} adressen, {1} veranderen, {2} verschillen per toestand (★). Rondes: {3}, bijgewerkt {4}.": "{0} addresses, {1} change, {2} differ per state (★). Rounds: {3}, updated {4}.",
  "Wisselingen": "Changes",
  "Laatste": "Last",
  "in volglijst": "in watch list",
  "Geen adressen om te tonen.": "No addresses to show.",
  "Werkwijze": "How to",
  "Gebied (hex)": "Area (hex)",
  "Startadres": "Start address",
  "Eindadres": "End address",
  "Stap": "Step",
  "Pauze (ms)": "Pause (ms)",
  "Notitie": "Note",
  "Start dump": "Start dump",
  "Nachtverkenning (alle gebieden)": "Night survey (all areas)",
  "Verkent alle 256 gebieden (00–FF) met alleen leesvragen. Fase 1: elk gebied grof (stap 256, ±1,5 uur). Fase 2: gebieden die iets anders geven dan alleen C1 01 (of 3 of meer time-outs), het hele gebied met stap 16 (±6 min per gebied). Fase 3: de randen van elk stuk dat antwoordt precies (stap 1). Fase 4: gebieden volgorde C0–CF, 00–3F, D0–FF, tot de eindtijd. Snel (standaard): per gebied alleen de 8.192 registernummers waarvan het laatste hexcijfer, met XOR verrekend met de eerste drie, 1 of E is; dat geldt voor 137 van de 146 bekende C-registers (±12 min per gebied). Volledig: stap 1 (±1,5 uur per gebied), vindt ook de uitzonderingen. 40–BF zijn byteweergaven (4x = lage byte, 8x = hoge byte van Cx; 87 = woord van 07) en worden in fase 4 overgeslagen, tenzij je ze aanvinkt. C4 en C6 zijn al volledig gescand en worden in fase 2 en 4 overgeslagen. Stopt helemaal als de Loria offline gaat; een gebied dat 10 keer achter elkaar niet antwoordt wordt overgeslagen. Resultaat: twee bestanden (overzicht en vondsten) in de lijst hieronder.":
    "Surveys all 256 areas (00–FF) using read requests only. Phase 1: every area coarsely (step 256, ±1.5 hours). Phase 2: areas that return anything other than only C1 01 (or 3 or more time-outs), the whole area with step 16 (±6 min per area). Phase 3: the edges of every block that answers, exactly (step 1). Phase 4: areas in the order C0–CF, 00–3F, D0–FF, until the end time. Fast (default): per area only the 8,192 register numbers whose last hex digit, XORed with the first three, is 1 or E; this holds for 137 of the 146 known C registers (±12 min per area). Complete: step 1 (±1.5 hours per area), also finds the exceptions. 40–BF are byte views (4x = low byte, 8x = high byte of Cx; 87 = word of 07) and are skipped in phase 4 unless you tick them. C4 and C6 have already been scanned completely and are skipped in phases 2 and 4. Stops completely if the Loria goes offline; an area that fails to answer 10 times in a row is skipped. Result: two files (overview and findings) in the list below.",
  "Fase 4 ook 40–BF (byteweergaven, normaal niet nodig)": "Phase 4 also 40–BF (byte views, normally not needed)",
  "Fase 4": "Phase 4", "Snel: alleen nummers met controlecijfer (±12 min per gebied)": "Fast: only numbers with a check digit (±12 min per area)",
  "Volledig: stap 1 (±1,5 uur per gebied)": "Complete: step 1 (±1.5 hours per area)",
  "Wat": "What", "Fase 1 t/m 4 (hele nacht)": "Phases 1 to 4 (whole night)", "Alleen fase 1 (test terwijl je thuis bent, ±1,5 uur)": "Phase 1 only (test while you are home, ±1.5 hours)",
  "Alleen fase 4 (vervolg van een vorige nacht)": "Phase 4 only (continuing a previous night)", "Eindtijd": "End time", "Fase 4 vanaf gebied": "Phase 4 from area",
  "Start nachtverkenning": "Start night survey", "Nachtverkenning gestart.": "Night survey started.",
  "Eindtijd als uu:mm.": "End time as hh:mm.", "Fase 4 vanaf: gebied als 2 hexadecimale tekens, bijv. C0.": "Phase 4 from: area as 2 hexadecimal characters, e.g. C0.",
  "Alleen fase 1: ongeveer {0}; stopt uiterlijk om {1}.": "Phase 1 only: about {0}; stops at {1} at the latest.",
  "Fase 4 vanaf gebied {0} tot {1} (over {2}): ongeveer {3} gebied(en), elk ±{4}.": "Phase 4 from area {0} until {1} (in {2}): about {3} area(s), each ±{4}.",
  "Stopt om {0} (over {1}). Fase 1 ±{2}, fase 2 ±6 min per gebied dat iets geeft, daarna fase 4 vanaf {3}: ongeveer {4} gebied(en).": "Stops at {0} (in {1}). Phase 1 ±{2}, phase 2 ±6 min per area that returns something, then phase 4 from {3}: about {4} area(s).",
  " Het overzicht noemt aan het eind bij welk gebied fase 4 de volgende keer verder kan.": " At the end, the overview names the area where phase 4 can continue next time.",
  "Nachtverkenning fase {0}, gebied {1} ({2} van {3}): {4} van {5}": "Night survey phase {0}, area {1} ({2} of {3}): {4} of {5}",
  " · fase klaar over ongeveer {0}": " · phase done in about {0}", " · stopt over {0}": " · stops in {0}", "verkenning fase {0}": "survey phase {0}",
  "verkenning: overzicht": "survey: overview",
  " Gebied {0} hoort bij 40–BF en wordt overgeslagen; fase 4 begint bij het eerstvolgende gebied.": " Area {0} is in 40–BF and is skipped; phase 4 starts at the next area.", "verkenning: vondsten": "survey: findings",
  "Stop": "Stop",
  "Test gebiedsbyte": "Test area byte",
  "Opgeslagen dumps": "Saved dumps",
  "Vergelijken": "Compare",
  "Dump A (voor)": "Dump A (before)",
  "Dump B (na)": "Dump B (after)",
  "Rust 1 (optioneel)": "Rest 1 (optional)",
  "Rust 2 (optioneel)": "Rest 2 (optional)",
  "Waarde was": "Value was",
  "Waarde wordt": "Value becomes",
  " Dit is het programmagebied: doe dat alleen als het werkgeheugen (F100–FFFF) niet genoeg oplevert.": " This is the program area: only do this if the working memory (F100–FFFF) does not reveal enough.",
  "{0} s": "{0} s",
  "Dump gestart.": "Dump started.",
  " · gepauzeerd (wacht op de Loria)": " · paused (waiting for the Loria)",
  "compleet": "complete",
  "gestopt": "stopped",
  "onvolledig": "incomplete",
  "bezig": "running",
  "Dump": "Dump",
  "Status": "Status",
  "Grootte": "Size",
  "Downloaden": "Download",
  "Verwijderen": "Delete",
  "Nog geen dumps.": "No dumps yet.",
  "(geen)": "(none)",
  "Zeker? Klik nog eens": "Sure? Click again",
  "Kies twee verschillende dumps.": "Choose two different dumps.",
  "Let op: de dumps hebben een ander gebied ({0} en {1}).": "Note: the dumps have a different area ({0} and {1}).",
  "{0} adressen verschillen, {1} gelijk, {2} verborgen omdat ze in rust ook veranderen.": "{0} addresses differ, {1} equal, {2} hidden because they also change at rest.",
  " {0} passen bij {1} → {2} (gemarkeerd).": " {0} match {1} → {2} (highlighted).",
  "Adres": "Address",
  "Code": "Code",
  "Verschil": "Difference",
  "Volg dit adres": "Watch this address",
  "Vergelijken mislukt: ": "Comparison failed: ",
  "{0} staat al in de volglijst.": "{0} is already in the watch list.",
  "De volglijst is vol (32).": "The watch list is full (32).",
  "{0} staat in de volglijst; de waarde komt na de volgende ronde.": "{0} is in the watch list; the value arrives after the next round.",
  "verwacht 2 bytes, eerste 2D, als 0x80 = 2 bytes lezen": "expect 2 bytes, first 2D, if 0x80 = read 2 bytes",
  "1 byte, buur van parameter 32": "1 byte, neighbour of parameter 32",
  "1 byte werkgeheugen": "1 byte working memory",
  "2 bytes werkgeheugen": "2 bytes working memory",
  "{0} byte(s): {1}": "{0} byte(s): {1}",
  "foutcode {0}": "error code {0}",
  "geen antwoord": "no answer",
  "Slim stoken": "Smart heating",
  "Externe invoer (MQTT)": "External input (MQTT)",
  "Nu": "Now",
  "Vrij": "Free",
  "Prijs goedkoop": "Price cheap",
  "Prijs duur": "Price expensive",
  "Tijd": "Time",
  "basissetpoint": "base setpoint",
  "vrij": "free",
  "tijd nog onbekend": "time not known yet",
  "Netvermogen": "Grid power",
  " (teruglevering)": " (export)",
  "staat uit": "is off",
  "actief": "active",
  "Prijzen": "Prices",
  "{0} uur vooruit, tot {1}": "{0} hours ahead, until {1}",
  "geen": "none",
  "Compressorstarts": "Compressor starts",
  "Warmte CV": "Heat CH",
  "Prijs per kWh warmte": "Price per kWh of heat",
  "{0} t.o.v. daggemiddelde": "{0} vs daily average",
  "blokstook": "block heating",
  "Zonnepanelen": "Solar panels",
  "Prijs": "Price",
  "storing": "fault",
  "Zonnestroom": "Solar power",
  "Van": "From",
  "Tot": "To",
  "zonneboost": "solar boost",
  "Blokstook": "Block heating",
  "Uit": "Off",
  "Wacht": "Waiting",
  "Pauze": "Pause",
  "Storing": "Fault",
  "al {0}": "for {0}",
  "{0} min": "{0} min",
  "{0} u {1} min": "{0} h {1} min",
  "Groene achtergrond = tapwater.": "Green background = hot water.",
  "uitgezet": "switched off",
  "Loria offline": "Loria offline",
  // ---- 1.9.0: volglijst-trend en schrijfbewaking
  'Volglijst: weergave en trend': 'Watch list: display and trend', '1 uur': '1 hour', '4 uur': '4 hours', 'Weergave opslaan': 'Save display',
  'CSV van deze periode': 'CSV of this period', 'Trend wissen': 'Clear trend', 'Trend gewist': 'Trend cleared', 'Dump-vondsten toevoegen': 'Add dump findings',
  'Naam': 'Name', 'Weergave': 'Display', 'As': 'Axis', 'In Trends': 'In Trends', 'Waarde': 'Value', 'naam': 'name', 'links': 'left', 'rechts': 'right',
  'De volglijst is leeg.': 'The watch list is empty.', 'Weergave opgeslagen.': 'Display saved.', 'Nog geen trendwaarden.': 'No trend values yet.',
  'Zet eerst codes in de volglijst.': 'Add codes to the watch list first.', 'Volglijst': 'Watch list',
  'hoge byte': 'high byte', 'lage byte': 'low byte', 'bytes omgedraaid': 'bytes swapped', 'bytes omgedraaid ÷ 10': 'bytes swapped ÷ 10',
  'timer min:s → min': 'timer min:s → min', 'timer u:min → uur': 'timer h:min → hours', 'teller 0,01 Wh → kW (met code+2)': 'counter 0.01 Wh → kW (with code+2)',
  'teller 0,01 Wh → kWh (met code+2)': 'counter 0.01 Wh → kWh (with code+2)', 'u': 'h',
  'Dump-vondsten staan in de volglijst; de eerste trendwaarde komt binnen 2 minuten.': 'Dump findings are in the watch list; the first trend value arrives within 2 minutes.',
  '{0} minuutwaarden in deze periode. Klik op een naam om de lijn aan of uit te zetten.': '{0} one-minute values in this period. Click a name to show or hide the line.',
  'Let op: voor {0} ontbreekt code+2 (hoog woord) in de volglijst.': 'Note: code+2 (high word) is missing from the watch list for {0}.',
  'De volglijst bewaart 7 dagen; ouder is leeg.': 'The watch list keeps 7 days; older is empty.',
  'Minuutwaarden van de volglijst (Registers → Volglijst: weergave en trend).': 'One-minute values of the watch list (Registers → Watch list: display and trend).',
  'Alleen lezen': 'Read only',
  'Groene achtergrond = tapwater. Debiet (rechteras): ±13–14 L/min = zones dicht (bypass), 15–17 L/min = zones open, ±22 L/min = tapwater.': 'Green background = hot water. Flow (right axis): ±13–14 L/min = zones closed (bypass), 15–17 L/min = zones open, ±22 L/min = hot water.', 'bijv. 21,0': 'e.g. 21.0', 'bijv. 29,8': 'e.g. 29.8', 'Na': 'After', 'Staat': 'Status', 'onze waarde': 'our value', 'overschreven': 'overwritten',
  'lezen mislukt': 'read failed', 'Terugzetten: {0}': 'Restore: {0}', 'Automatisch terugzetten (als de waarde er nog staat) over {0} s.': 'Automatic restore (if the value is still there) in {0} s.',
  'C4 (klok, test)': 'C4 (clock, test)', 'C6 (test)': 'C6 (test)', 'Terugzetten': 'Restore', 'Testen minimale draaitijd (werkgeheugen)': 'Minimum run time tests (RAM)', 'nu of 15:43': 'nu (now) or 15:43', '210 of 0x00D2': '210 or 0x00D2', 'klok: {0}': 'clock: {0}',
  '(netwerktijd; wordt bij bevestigen opnieuw genomen)': '(network time; taken again on confirm)', '87 (parameters)': '87 (parameters)', 'C4 (klok)': 'C4 (clock)', 'Adres: 4 hexadecimale tekens, bijv. 8247.': 'Address: 4 hex characters, e.g. 8247.',
  'Schrijfacties vandaag: {0}. Maximum {1} per EEPROM-pagina per dag, schrijfrem {2} min per adres (Instellingen → Loria).': 'Writes today: {0}. Maximum {1} per EEPROM page per day, write brake {2} min per address (Settings → Loria).',
  'geen': 'none', '{0}: {1}×': '{0}: {1}×',
  'Max. schrijfacties per EEPROM-pagina per dag': 'Max. writes per EEPROM page per day', 'Schrijfrem per adres (min)': 'Write brake per address (min)',
  'Elke minuut wordt de laatste waarde van elke volglijstcode bewaard, 7 dagen lang (ook na herstart). Kies per code hoe de ruwe 2 bytes gelezen worden. Bij 87-codes is het antwoord [adres+1, adres]: "hoge byte" is dus adres+1. "In Trends" zet de code ook in Trends → Detail.':
    'Every minute the latest value of each watch-list code is stored, for 7 days (also after a restart). Choose per code how the 2 raw bytes are read. For 87 codes the reply is [address+1, address], so "high byte" is address+1. "In Trends" also shows the code in Trends → Detail.',
  '"Dump-vondsten toevoegen" zet de RAM-adressen uit de dumps van 29 november erbij (compressor %, vraag CV/tapwater, energietellers, actief kanaal, compressortimers), met een passende weergave.':
    '"Add dump findings" adds the RAM addresses from the 29 November dumps (compressor %, heating/DHW demand, energy counters, active channel, compressor timers) with a suitable display.',
  'Geldt voor alles samen: Bediening, MQTT en expert. Standaard 10.': 'Applies to everything together: controls, MQTT and expert. Default 10.',
  'Minimale tijd tussen twee handmatige schrijfacties op hetzelfde adres (webpagina, MQTT, expert). 0 = uit. Standaard 15.':
    'Minimum time between two manual writes to the same address (web page, MQTT, expert). 0 = off. Default 15.',
  'Bediening via MQTT toestaan': 'Allow control via MQTT', 'Topics': 'Topics', 'Elektrisch vermogen': 'Electrical power', 'Koudste kamer': 'Coldest room', 'Warmste kamer': 'Warmest room',
  'Bediening via MQTT': 'Control via MQTT', 'aan': 'on', 'uit (Instellingen → MQTT)': 'off (Settings → MQTT)', '{0} · {1} geleden': '{0} · {1} ago', '{0} · verouderd ({1} geleden)': '{0} · stale ({1} ago)',
  'nog niets ontvangen': 'nothing received yet', 'ontvangen': 'received',
  // ---- 1.10.0: bediening
  'Bediening': 'Controls', 'Toegang': 'Access', 'Programma verwarming': 'Heating programme', 'Programma tapwater': 'DHW programme',
  'Verwarming': 'Heating', 'Tapwater': 'Hot water', 'Kamer': 'Room', 'Lading': 'Charge', 'Compressor': 'Compressor',
  'Bedrijfsstand': 'Operating mode', 'Uit': 'Off', 'Eco': 'Eco', 'Comfort': 'Comfort', 'PROG': 'PROG', 'Afwezig': 'Away', 'Zeker uit?': 'Really off?',
  'Kamersetpoint comfort': 'Comfort room setpoint', 'Comfort-temperatuur': 'Comfort temperature', 'Eco-temperatuur': 'Eco temperature',
  'Nu opwarmen': 'Heat now', 'Wie is leidend?': 'Who is leading?', 'Display': 'Display', 'Tijden wijzigen': 'Change times', 'blok {0}': 'block {0}', 'begin': 'start', 'einde': 'end',
  'Maandag naar alle dagen': 'Monday to all days', 'Maandag naar ma–vr': 'Monday to Mon–Fri', 'Huidige tijden': 'Current times', 'display toont andere tijden': 'display shows other times',
  'Loribus bewaakt ✓': 'Loribus is guarding ✓', 'wijkt af van Loribus': 'differs from Loribus', 'Loribus stopt vandaag met terugzetten': 'Loribus stops restoring for today',
  'Schrijven naar het werkgeheugen: {0} van {1} woorden…': 'Writing to working memory: {0} of {1} words…', 'Teruglezen…': 'Reading back…', 'Bezig met schrijven naar het werkgeheugen…': 'Writing to working memory…',
  'Klok Loria: nog niet vergeleken met de netwerktijd.': 'Loria clock: not yet compared with network time.', 'Klok Loria {0} · gelijk aan de netwerktijd.': 'Loria clock {0} · matches network time.',
  'Loribus is leidend: het huidige programma wordt bewaakt.': 'Loribus is leading: the current programme is guarded.', 'Het display is leidend; Loribus bewaakt niet meer.': 'The display is leading; Loribus no longer guards.',
  'Compressor en ontdooien vandaag': 'Compressor and defrost today', 'Afgeronde draaiperiodes': 'Completed run periods', 'Looptijd vandaag': 'Run time today', 'Gemiddelde periode': 'Average period',
  'Kortste / langste periode': 'Shortest / longest period', 'Loopt nu': 'Running now', 'Gemiddelde last tijdens draaien': 'Average load while running', 'Ontdooiingen': 'Defrosts', 'Laatste ontdooiing': 'Last defrost', 'nee': 'no', '{0} min': '{0} min', 'Stoppen': 'Stop', 'Schrijven': 'Write', "Weekprogramma's": 'Weekly programmes', 'Opnieuw lezen': 'Read again',
  'Stooklijn en circuit': 'Heating curve and circuit', 'alleen lezen': 'read only', 'Helling (30)': 'Slope (30)', 'Verschuiving (31)': 'Offset (31)',
  'Max. aanvoer (32)': 'Max. supply (32)', 'Invloed ruimtevoeler (33)': 'Room sensor influence (33)', 'Pompstand (70)': 'Pump setting (70)',
  'Gewenste aanvoer nu': 'Desired supply now', 'Pompsnelheid nu': 'Pump speed now', 'geen comfortblok': 'no comfort block', 'gelezen {0}': 'read {0}',
  'Bezig met lezen…': 'Reading…', 'Nog niet gelezen.': 'Not read yet.', 'ma': 'Mon', 'di': 'Tue', 'wo': 'Wed', 'do': 'Thu', 'vr': 'Fri', 'za': 'Sat', 'zo': 'Sun',
  'Bezig': 'Busy', 'Geen': 'None', 'Aan': 'On', 'Ontdooien': 'Defrosting', 
  'gemeten {0}': 'measured {0}', 'setpoint comfort': 'comfort setpoint', 
  'Geschreven en teruggelezen: OK.': 'Written and read back: OK.', 'Al ingesteld; niet geschreven.': 'Already set; not written.',
  '{0}: lezen, schrijven en teruglezen…': '{0}: reading, writing and reading back…',
  'Zet de stand op comfort tot de lading klaar is en daarna terug (2 schrijfacties).': 'Sets the mode to comfort until the charge is done, then back (2 writes).',
  'Comfort aangezet; wacht tot de lading begint (max. 20 min).': 'Comfort set; waiting for the charge to start (max. 20 min).',
  'Lading loopt; daarna terug naar {0}.': 'Charging; then back to {0}.', 'Bezig met terugzetten naar {0}…': 'Restoring {0}…',
  'Nu opwarmen gestopt; de stand gaat terug.': 'Heat now stopped; the mode is being restored.', 'Bezig met lezen; klaar binnen ongeveer 10 s.': 'Reading; done in about 10 s.',
  'Kamersetpoint eco': 'Eco room setpoint',
  // ---- 1.13 levensduur, bediening
  'Automatisch': 'Automatic',
  'Bedrijfsstand verwarming': 'Heating mode',
  'Schrijfacties en levensduur': 'Writes and service life', 'Waarom zo weinig schrijfacties?': 'Why so few writes?', 'Vandaag': 'Today', 'Dit jaar': 'This year', 'Totaal geteld': 'Total counted', 'Levensduur gebruikt': 'Service life used',
  'Status': 'Status',
  'setpoint · eco {0}': 'setpoint · eco {0}', 'Eco mag niet hoger zijn dan comfort.': 'Eco must not be higher than comfort.',
  'Schrijfacties vandaag: {0} (max. {1} per EEPROM-pagina, rem {2} min per adres)': 'Writes today: {0} (max. {1} per EEPROM page, brake {2} min per address)',
  // ---- 1.18: installateursinstellingen, warmtevermogen en geschatte COP
  'Installateursinstellingen': 'Installer settings', 'stooklijn, max. aanvoer en parameters 7, 8, 71, 73': 'heating curve, max. supply and parameters 7, 8, 71, 73',
  'Stooklijn verschuiving (par. 31)': 'Heating curve offset (par. 31)',
  'Bevestig {0} (topt af)': 'Confirm {0} (caps heating)', 'Waarde buiten het bereik {0}–{1}.': 'Value outside the range {0}–{1}.',
  'Stooklijn helling (par. 30)': 'Heating curve slope (par. 30)', 'Elektrisch element verwarming (par. 7)': 'Electric element heating (par. 7)',
  'Elektrisch element tapwater (par. 8)': 'Electric element hot water (par. 8)', 'Automatische omschakeling stand-by (par. 71)': 'Automatic standby switching (par. 71)',
  'Antilegionella (par. 73)': 'Anti-legionella (par. 73)',
  'Toegestaan': 'Allowed', 'Verboden': 'Prohibited', 'Handmatig': 'Manual',
  'Bevestig: {0}': 'Confirm: {0}',
  'Schema': 'Diagram', 'Schema van de installatie': 'Installation diagram', 'Buitenunit': 'Outdoor unit', 'Condensor': 'Condenser',
  'buiten {0}': 'outdoor {0}', 'luchtvoeler {0}': 'air sensor {0}', 'koudemiddel {0}': 'refrigerant {0}', 'aanvoer {0}': 'supply {0}', 'retour {0}': 'return {0}',
  'pomp {0}': 'pump {0}', 'compressor {0}': 'compressor {0}', 'elektrisch {0}': 'electric {0}', 'elektrisch –': 'electric –', 'aanvoer {0} · doel {1}': 'supply {0} · target {1}', 'ΔT {0}': 'ΔT {0}', 'vandaag {0} kWh': 'today {0} kWh', 'modus {0}': 'mode {0}', 'stand {0}': 'setting {0}', 'klep: vat': 'valve: tank', 'klep: verwarming': 'valve: heating', 'par. 7: {0}': 'par. 7: {0}', 'aan · par. 7: {0}': 'on · par. 7: {0}', 'par. 8: {0}': 'par. 8: {0}',
  'doel {0}': 'target {0}', 'geen warmte': 'no heat', 'verboden': 'prohibited', 'toegestaan': 'allowed',
  'compressor aan': 'compressor on', 'bijverwarming aan': 'backup heater on', 'COP {0}': 'COP {0}',
  'vat': 'tank', 'verwarming': 'heating', 'antilegionella aan': 'anti-legionella on', 'antilegionella uit': 'anti-legionella off', 'Element tapwater vrijgeven voor antilegionella': 'Release hot-water element for anti-legionella',
  // ---- 1.18.8: vaste teksten van de schema-pagina
  'vloeistof': 'liquid', 'koudemiddel': 'refrigerant', 'Binnenunit · module met vat': 'Indoor unit · module with tank',
  'bijverwarming 3 kW': 'backup heater 3 kW', 'pompblok (3)': 'pump block (3)', 'terugslagklep': 'check valve', 'debietmeter': 'flow meter', 'expansievat 8 L': 'expansion vessel 8 L',
  'vuilfilter': 'dirt filter', 'Vat 190 L': 'Tank 190 L', 'Vat 190 L · {0}': 'Tank 190 L · {0}', 'warm uit (9)': 'hot out (9)', 'koud in (8)': 'cold in (8)', '1,6 kW · niet uitgelezen': '1.6 kW · not read',
  'Onderdelen volgens de installatiehandleiding van de Loria duo 6000 (fig. 7) en de onderdelenlijst van module 023010: de retour van verwarming en vat gaat via het pompblok (3: circulatiepomp en driewegklep), het vuilfilter, de retourvoeler en de debietmeter naar de condensor; daarna volgen de bijverwarming 3 kW, de aanvoervoeler en de splitsing naar de verwarming (via een terugslagklep) en naar de spiraal in het vat. Vat van 190 L met onderin een element van 1,6 kW, expansievat van 8 L. Afgeleid uit de tekeningen en de metingen, niet letterlijk vermeld: het pompblok zit waarschijnlijk in de retour (de retourleiding van de verwarming komt erin uit en de aanvoervoeler ziet ook bij tapwater stromend water), en de bijverwarming zit vóór de aanvoervoeler (haar warmte telt mee in debiet × ΔT). De precieze leidingloop in de module en de plek van het expansievat zijn schematisch getekend. De stand van de driewegklep en het element in het vat leest Loribus sinds 1.18.11 uit (87 F622 en 87 F68A, gevonden met testparameter 96; nog te bevestigen in normaal bedrijf). Zonder die waarde wordt de klepstand afgeleid uit de bedrijfsfase. De bijverwarming licht op zodra de Loria haar aan meldt, ook als par. 7 op verboden staat (in november zo gezien, vermoedelijk een beveiliging). Op het display tonen info 8 en info 17 of elk element aan staat.': 'Components according to the Loria duo 6000 installation manual (fig. 7) and the parts list of module 023010: the return from heating and tank passes the pump block (3: circulation pump and three-way valve), the dirt filter, the return sensor and the flow meter to the condenser; then come the 3 kW backup heater, the supply sensor and the split to the heating (via a check valve) and to the coil in the tank. 190 L tank with a 1.6 kW element at the bottom, 8 L expansion vessel. Derived from the drawings and the measurements, not stated literally: the pump block is probably in the return (the heating return pipe runs into it and the supply sensor sees flowing water during hot water too), and the backup heater sits before the supply sensor (its heat counts in flow × ΔT). The exact pipe routing inside the module and the position of the expansion vessel are drawn schematically. Since 1.18.11 Loribus reads the position of the three-way valve and the element in the tank (87 F622 and 87 F68A, found with test parameter 96; still to be confirmed in normal operation). Without that value the valve position is derived from the operating phase. The backup heater lights up as soon as the Loria reports it on, also when par. 7 is set to prohibited (seen in November, probably a protection). On the display, info 8 and info 17 show whether each element is on.',
  'Onderdeel (handleiding)': 'Component (manual)', 'Wat Loribus leest': 'What Loribus reads', 'Nu': 'Now', 'Buitenvoeler': 'Outdoor sensor', 'buiten': 'outdoor',
  'Luchtvoeler buitenunit': 'Outdoor unit air sensor', 'buitenunit (C4 74B6)': 'outdoor unit (C4 74B6)', 'Condensatievoeler (27)': 'Condensation sensor (27)',
  'Voeler aanvoer PAC (25, T5)': 'Heat pump supply sensor (25, T5)', 'aanvoer · doel': 'supply · target', 'Voeler retour PAC (26, T6)': 'Heat pump return sensor (26, T6)', 'retour': 'return',
  'Voeler vat (28, T8)': 'Tank sensor (28, T8)', 'tapwater · setpoint': 'hot water · setpoint', 'Debietmeter (21)': 'Flow meter (21)', 'debiet': 'flow',
  'Hydraulisch blok (3): circulatiepomp': 'Hydraulic block (3): circulation pump', 'pompsnelheid · pompstand (par. 70)': 'pump speed · pump setting (par. 70)',
  'Hydraulisch blok (3): driewegklep (waarschijnlijk in de retour)': 'Hydraulic block (3): three-way valve (probably in the return)', 'stand klep (87 F622, sterk; anders afgeleid uit de bedrijfsfase)': 'valve position (87 F622, strong; otherwise derived from the operating phase)', 'afgeleid uit de bedrijfsfase': 'derived from the operating phase',
  'Bijverwarming 3 kW (16) · display info 8': 'Backup heater 3 kW (16) · display info 8', 'par. 7 · bijverwarming (C6 72D6)': 'par. 7 · backup heater (C6 72D6)',
  'Element tapwater 1,6 kW (22) · display info 17': 'Hot-water element 1.6 kW (22) · display info 17',
  'par. 8 · antilegionella par. 73 · aan (87 F68A, sterk)': 'par. 8 · anti-legionella par. 73 · on (87 F68A, strong)', '1,6 kW · aan': '1.6 kW · on', '1,6 kW · uit': '1.6 kW · off', '(afgeleid)': '(derived)', 'element vat aan': 'tank element on', 'element aan': 'element on', 'element uit': 'element off', 'Ruimtevoeler (optie)': 'Room sensor (option)',
  'gemeten kamer · gewenste kamer': 'measured room · requested room',
  'Expansievat 8 L (14), vuilfilter (17), terugslagklep, overstortventiel (12), ontluchter (13), manometer (19)': 'Expansion vessel 8 L (14), dirt filter (17), check valve, safety valve (12), air vent (13), pressure gauge (19)',
  'niet uit te lezen': 'cannot be read', 'Schema van de installatie met actuele waarden': 'Installation diagram with current values',
  'Nu: par. 8 tijdelijk vrijgegeven door Loribus.': 'Now: par. 8 temporarily released by Loribus.', 'Vandaag klaar.': 'Done for today.', 'Fout: {0}': 'Error: {0}',
  'Automaat aan: par. 8 wordt alleen rond de antilegionellacyclus vrijgegeven.': 'Automation on: par. 8 is only released around the anti-legionella cycle.', 'Automaat uit.': 'Automation off.', 'Bevestig: {0} (par. 8 verbiedt element)': 'Confirm: {0} (par. 8 prohibits the element)', 'Bevestig: {0} (blokkeert par. 73)': 'Confirm: {0} (blocks par. 73)',
  'Let op: antilegionella (par. 73) staat aan, maar par. 8 verbiedt het element voor tapwater. De cyclus van vrijdag 03:00 mislukt dan; na 3 keer volgt fout 148.': 'Note: anti-legionella (par. 73) is on, but par. 8 prohibits the hot-water element. The Friday 03:00 cycle will then fail; after 3 attempts error 148 follows.', 'COP geschat': 'COP estimated', 'COP gemeten: {0}': 'COP measured: {0}',
  'COP geschat (rechteras) = {0} × Carnot met aanvoer + 3 K en buitentemperatuur − 6 K, alleen als de compressor draait en niet ontdooit. Berekend uit de opgeslagen 5-minuutwaarden: met de buitentemperatuur, niet de luchtvoeler van de buitenunit zoals op het overzicht.': 'COP estimated (right axis) = {0} × Carnot with supply + 3 K and outdoor temperature − 6 K, only while the compressor runs and is not defrosting. Calculated from the stored 5-minute values: with the outdoor temperature, not the outdoor-unit air sensor used on the overview.', 'Bevestig {0}': 'Confirm {0}',
  'Nog niet alle parameters gelezen (elke 10 min, of druk op Opnieuw lezen).': 'Not all parameters read yet (every 10 min, or press Read again).',
  'COP (geschat)': 'COP (estimated)', 'gemeten': 'measured', 'gemeten · geschat {0}': 'measured · estimated {0}', 'compressor uit': 'compressor off',
  'geen schatting': 'no estimate', 'schatting: {0} × Carnot': 'estimate: {0} × Carnot', 'Loria · debiet × ΔT {0} kW': 'Loria · flow × ΔT {0} kW',
  'volgens de Loria': 'according to the Loria', 'ontdooien': 'defrosting', 'Factor geschatte COP': 'Estimated COP factor',
  // ---- 1.18.15: foutcodes en SCOP
  'Storing Loria': 'Loria fault', 'alle foutcodes': 'all fault codes', 'Foutcodes Loria': 'Loria fault codes',
  'Er{0} – onbekende code (niet in de handleiding)': 'Er{0} – unknown code (not in the manual)',
  '(grote fout: veiligheidsmodus)': '(major fault: safety mode)', '(kleine fout)': '(minor fault)',
  'Nu op het display: Er{0}': 'Now on the display: Er{0}', 'Geen storing op het display': 'No fault on the display',
  'Foutcodelijst niet geladen.': 'Fault code list not loaded.', 'Soort': 'Type', 'Omschrijving': 'Description',
  'Mogelijke oorzaak': 'Possible cause', 'groot (stop)': 'major (stop)', 'klein': 'minor', 'Knipperlicht': 'Blink code',
  'Uit de installatiehandleiding (§8.2 en §8.3). Loribus leest de code van het display mee (87 FCF5) en meldt hem op Overzicht, in het logboek en via MQTT (storing_code, storing_tekst en melding/storing_loria). Een kleine fout laat de warmtepomp doordraaien; een grote fout zet hem in de veiligheidsmodus. Na het oplossen: OK op het display.':
    'From the installation manual (§8.2 and §8.3). Loribus reads the code shown on the display (87 FCF5) and reports it on Overview, in the log and via MQTT (storing_code, storing_tekst and melding/storing_loria). A minor fault lets the heat pump keep running; a major fault puts it in safety mode. After fixing the cause: OK on the display.',
  'Codes buitenunit (bij Er66, inforegel 18)': 'Outdoor unit codes (with Er66, info line 18)',
  'Deze code staat alleen op het display (inforegel 18); het register is nog niet gevonden. Knipperlicht: LED 2 / LED 1 op de interfacekaart / LED op de EU-kaart.':
    'This code is only shown on the display (info line 18); its register has not been found yet. Blink code: LED 2 / LED 1 on the interface board / LED on the outdoor unit board.',
  'nog geen afgesloten dagen met stroomgegevens': 'no closed days with electricity data yet',
  'Vloerverwarming': 'Underfloor heating', 'Buiten vandaag': 'Outdoor today', 'SCOP seizoen': 'SCOP season', 'SCOP 30 dagen': 'SCOP 30 days',
  'SCOP 7 dagen': 'SCOP 7 days', 'gemiddelde van vandaag': "today's average",
  'min {0} · max {1}': 'min {0} · max {1}', 'vanaf {0} · {1}/{2} dagen gemeten': 'from {0} · {1}/{2} days measured', 'geschat': 'estimated',
  'CV {0} · tapw. {1} kWh': 'heating {0} · hot water {1} kWh',
  // ---- 1.18.17: levensduur op Systeem (ontbrekende vertalingen)
  'max. {0} per pagina': 'max. {0} per page', 'budget {0}': 'budget {0}', 'sinds {0}': 'since {0}', 'van {0} cycli': 'of {0} cycles',
    'Nog geen schrijfacties geteld.': 'No writes counted yet.',
  // ---- 1.18.17: ontbrekende vertalingen (volledige controle van alle tabbladen)
  "Volgens de handleiding (fig. 7) en onderdelenlijst 023010; leidingen in de module schematisch.": "Per the manual (fig. 7) and parts list 023010; pipes inside the module drawn schematically.",
  "Onderdeel": "Component",
  "Aanvoer T5 (25) · doel": "Supply T5 (25) · target",
  "Retour T6 (26)": "Return T6 (26)",
  "Vat T8 (28) · setpoint": "Tank T8 (28) · setpoint",
  "Pomp (3) · stand (par. 70)": "Pump (3) · setting (par. 70)",
  "Driewegklep (3)": "Three-way valve (3)",
  "Bijverwarming 3 kW (16) · par. 7": "Backup heater 3 kW (16) · par. 7",
  "Element vat 1,6 kW (22) · par. 8": "Tank element 1.6 kW (22) · par. 8",
  "Kamervoeler (optie) · setpoint": "Room sensor (option) · setpoint",
  "Elke schrijfactie slijt het EEPROM van de Loria-regelaar een beetje. Schrijf daarom alleen wat nodig is; zie": "Every write wears the EEPROM of the Loria controller a little. So only write what is needed; see",
  "Systeem → Waarom zo weinig schrijfacties": "System → Why so few writes",
  ". De installateursinstellingen staan ook onder Instellingen.": ". The installer settings are under Settings.",
  "Parameter MODE (87 8241). PROG volgt het weekprogramma; buiten de programmablokken geldt eco.": "Parameter MODE (87 8241). PROG follows the weekly schedule; outside the schedule blocks eco applies.",
  "87 8247 · 16–24 °C, niet lager dan eco · nu": "87 8247 · 16–24 °C, not below eco · now",
  ". Nu actief op de Loria:": ". Now active on the Loria:",
  "87 824B · 16–24 °C, niet hoger dan comfort · nu": "87 824B · 16–24 °C, not above comfort · now",
  ". Geldt in stand Eco en buiten de PROG-blokken.": ". Applies in Eco mode and outside the PROG blocks.",
  "Parameter SWW-MODE (87 8243). PROG volgt het weekprogramma (comfortblokken), daarbuiten eco.": "Parameter DHW-MODE (87 8243). PROG follows the weekly schedule (comfort blocks), eco otherwise.",
  "87 817A · 45–60 °C · nu": "87 817A · 45–60 °C · now",
  "87 8264 · 35–50 °C · nu": "87 8264 · 35–50 °C · now",
  "Pauze verwarming": "Heating pause",
  "Pauze starten": "Start pause",
  "Via de par. 36-timer (87 F1E8) in het werkgeheugen: geen EEPROM-slijtage. Alleen de verwarming stopt, tapwater gaat door. Draait de compressor, dan stopt hij direct (kost een start). De pomp staat na ~3 min stil tot de pauze voorbij is. Werkt alleen als par. 36 groter is dan 0.": "Via the par. 36 timer (87 F1E8) in working memory: no EEPROM wear. Only heating stops, hot water continues. If the compressor is running it stops immediately (costs a start). The pump stops after ~3 min until the pause ends. Only works if par. 36 is above 0.",
  "Starten": "Start",
  "De regelaar werkt met de programma's in zijn werkgeheugen. Loribus kan die tijden schrijven: dat slijt het EEPROM niet. Het display toont de tijden uit het EEPROM; na een stroomuitval of na opslaan op het display gaat de regelaar weer daarvan uit. Gekleurd = comfort, leeg = eco. De lijn is de huidige tijd van de Loria.": "The controller runs the schedules in its working memory. Loribus can write those times: that does not wear the EEPROM. The display shows the times from the EEPROM; after a power cut or after saving on the display the controller goes back to those. Coloured = comfort, empty = eco. The line is the Loria's current time.",
  "Display: Loribus schrijft alleen als jij op Schrijven drukt; wijzigingen op het display blijven gelden. Loribus: Loribus onthoudt het programma, controleert het elke 10 minuten en zet het terug na een stroomuitval of een wijziging op het display (max. 12× per dag).": "Display: Loribus only writes when you press Write; changes on the display stay in force. Loribus: Loribus remembers the schedule, checks it every 10 minutes and restores it after a power cut or a change on the display (max. 12× per day).",
  "Pauzes verwarming": "Heating pauses",
  "Loribus verlengt alleen de uit-tijd na een stop die de Loria zelf maakt, dus er komt nooit een start bij. Dat gaat via de par. 36-timer in het werkgeheugen (87 F1E8), zonder EEPROM-slijtage. Alleen de verwarming stopt; tapwater gaat door. Vereist par. 36 groter dan 0 (aanrader 4). Geen pauze na tapwater of rond ontdooien. Handmatig starten of stoppen:": "Loribus only extends the off time after a stop the Loria makes itself, so it never adds a start. This uses the par. 36 timer in working memory (87 F1E8), without EEPROM wear. Only heating stops; hot water continues. Requires par. 36 above 0 (recommended 4). No pause after hot water or around defrosting. Start or stop manually:",
  "Pendelrem: na een korte run langer uit": "Anti-cycling: longer off after a short run",
  "Lerend: pauze per buitentemperatuur, leert van de volgende run": "Learning: pause per outdoor temperature, learns from the next run",
  "Vast: altijd de uit-tijd hieronder": "Fixed: always the off time below",
  "Doel minimale runtijd (min)": "Target minimum run time (min)",
  "Een run korter dan dit telt als pendelen. Standaard 30.": "A run shorter than this counts as cycling. Default 30.",
  "Uit-tijd na een korte run (min)": "Off time after a short run (min)",
  "Vast: altijd deze uit-tijd. Lerend: startwaarde per band; daarna past Loribus hem zelf aan.": "Fixed: always this off time. Learning: starting value per band; after that Loribus adjusts it itself.",
  "Dynamisch contract: in dure uren na elke stop langer uit": "Dynamic tariff: longer off after each stop in expensive hours",
  "Uit-tijd in dure uren (min)": "Off time in expensive hours (min)",
  "Duur = de duurste 30 % van de bekende uren (loribus/invoer/prijzen).": "Expensive = the most expensive 30 % of the known hours (loribus/invoer/prijzen).",
  "Zonnepanelen: bij teruglevering geen pauze en een eigen pauze afbreken": "Solar panels: no pause while exporting, and cancel our own pause",
  "Teruglevering vanaf (W)": "Export from (W)",
  "Langste pauze per keer (min)": "Longest pause each time (min)",
  "Automatische pauzes samen per dag (min)": "Automatic pauses per day in total (min)",
  "Geen pauze onder buiten (°C)": "No pause below outdoor (°C)",
  "Geen pauze als de koudste kamer kouder is dan (°C)": "No pause if the coldest room is colder than (°C)",
  "Geleerde pauzes per buitentemperatuur": "Learned pauses per outdoor temperature",
  "Run erna (gem.)": "Next run (avg.)",
  "Keren": "Times",
  "Prijzen komende 24 uur": "Prices next 24 hours",
  "Duur uur: pauzes langer (als \"dynamisch contract\" aan staat)": "Expensive hour: longer pauses (if \"dynamic tariff\" is on)",
  "Schrijft één 16-bit waarde naar 87 8131–8300 met functie 0x42 (ook in het werkgeheugen: programmablok F94A–FA20 en pauzetimer F1E8 van par. 36; daar geen EEPROM-slijtage). Gebied C4: alleen de klok en test 356E. Gebied C6 en 87 F275/F4B5/FCD0: testen minimale draaitijd (werkgeheugen). Alleen voor onderzoek: een verkeerde waarde kan de Loria verkeerd laten regelen of in storing zetten. Noteer altijd de oude waarde, zodat je kunt terugzetten.": "Writes one 16-bit value to 87 8131–8300 with function 0x42 (also in working memory: schedule block F94A–FA20 and pause timer F1E8 of par. 36; no EEPROM wear there). Area C4: only the clock and test 356E. Area C6 and 87 F275/F4B5/FCD0: minimum run time tests (working memory). Research only: a wrong value can make the Loria control badly or go into fault. Always note the old value so you can restore it.",
  "Klok (test, volgens LacsapOV): 7786 = uur en minuut (UU:MM), 7779 = maand en dag (DD-MM), 7776 = jaar. Waarde": "Clock (test, per LacsapOV): 7786 = hour and minute (HH:MM), 7779 = month and day (DD-MM), 7776 = year. Value",
  "nu": "now",
  "neemt de netwerktijd op het moment van bevestigen. De seconden zijn niet te zetten: de Loria kan tot een minuut verschillen.": "takes the network time at the moment you confirm. Seconds cannot be set: the Loria can differ by up to a minute.",
  "Doe elke test tijdens een CV-run, ongeveer 5 minuten na de start. Grenzen: aanvoer 15–35 °C en onder par. 32, kamer 15–22 °C, hooguit 5 K verschil met de huidige waarde, vraag 0–100, niet tijdens tapwater. Na het schrijven volgt Loribus de waarde na 1, 5, 15, 30, 60 en 120 s. Staat onze waarde er na 10 minuten nog, dan zet Loribus de oude terug.": "Do each test during a heating run, about 5 minutes after the start. Limits: supply 15–35 °C and below par. 32, room 15–22 °C, at most 5 K from the current value, demand 0–100, not during hot water. After writing, Loribus follows the value after 1, 5, 15, 30, 60 and 120 s. If our value is still there after 10 minutes, Loribus restores the old one.",
  "T1 aanvoer F275": "T1 supply F275",
  "T2 vraag FCD0": "T2 demand FCD0",
  "T3 kamer C6 150F": "T3 room C6 150F",
  "T4 aanvoer C6 1504": "T4 supply C6 1504",
  "T5 aanvoerdoel C4 356E": "T5 supply target C4 356E",
  "T6 kopie F4B5": "T6 copy F4B5",
  "Staat dit aan, dan mag een ander systeem de bedrijfsstanden, het eco-setpoint, de tapwatertemperaturen, \"nu opwarmen\" en de installateursinstellingen (stooklijn, max. aanvoer, par. 7, 8, 71, 73) schrijven via": "When on, another system may write the operating modes, the eco setpoint, the hot water temperatures, \"heat now\" and the installer settings (heating curve, max. supply, par. 7, 8, 71, 73) via",
  ". Lezen kan altijd. Elke opdracht gaat door dezelfde controles als de webpagina: \"Schrijven naar Loria toestaan\" (ook via": ". Reading is always possible. Every command passes the same checks as the web page: \"Allow writing to Loria\" (also via",
  "), grenzen, dagteller, rem en teruglezen. Het resultaat staat op": "), limits, daily counter, brake and read-back. The result is published on",
  ". Het kamersetpoint comfort (": ". The comfort room setpoint (",
  ") werkte al en blijft altijd beschikbaar.": ") already worked and is always available.",
  "De Loria meet zelf geen stroom. Publiceer het vermogen van een aparte kWh-meter op de groep van de warmtepomp via MQTT naar Loribus, vanuit je smart-home-systeem (Home Assistant, Homey, openHAB, Domoticz), Node-RED of de meter zelf. Dan berekent Loribus de gemeten COP en het verbruik per dag. Staat dit uit, dan toont het overzicht alleen de geschatte COP (zie hieronder) en verdwijnt het elektrisch verbruik van de pagina.": "The Loria does not measure electricity itself. Publish the power of a separate kWh meter on the heat pump circuit to Loribus via MQTT, from your smart home system (Home Assistant, Homey, openHAB, Domoticz), Node-RED or the meter itself. Loribus then calculates the measured COP and the daily consumption. When off, the overview only shows the estimated COP (see below) and electricity use disappears from the page.",
  "Zonder stroommeting toont Loribus een": "Without electricity metering Loribus shows an",
  "geschatte": "estimated",
  "COP: factor × Carnot-COP, met condensatie = aanvoer + 3 K en verdamping = luchtvoeler buitenunit − 6 K. Standaard 0,45. Met een stroommeting kun je de factor zo kiezen dat de schatting de gemeten COP volgt. Het blijft een schatting; de gemeten COP staat apart.": "COP: factor × Carnot COP, with condensing = supply + 3 K and evaporating = outdoor unit air sensor − 6 K. Default 0.45. With metering you can choose the factor so the estimate follows the measured COP. It remains an estimate; the measured COP is shown separately.",
  "Aanvoer verwarming: 5 min boven par. 32 + (K)": "Heating supply: 5 min above par. 32 + (K)",
  "Par. 32 is de max. aanvoer (nu meestal 45 °C), dus standaard 50 °C.": "Par. 32 is the max. supply (usually 45 °C), so 50 °C by default.",
  "Aanvoer tapwater: 5 min boven (°C)": "Hot water supply: 5 min above (°C)",
  "Geldt tijdens en tot 15 min na tapwater.": "Applies during and up to 15 min after hot water.",
  "Klok Loria wijkt meer af dan (min, 0 = uit)": "Loria clock deviates more than (min, 0 = off)",
  "Deze instellingen staan in het EEPROM van de regelaar, net als op het display in het installateursmenu. Elke wijziging telt mee in de schrijfbewaking en vraagt een tweede klik ter bevestiging. Loribus leest het hele woord, verandert alleen het eigen bit of byte en leest daarna terug. Helling en verschuiving delen één adres (825B), net als par. 7 en 8 (8223): na een wijziging geldt de schrijfrem (standaard 15 min) ook voor de andere.": "These settings live in the controller's EEPROM, just like the installer menu on the display. Every change counts in the write monitor and needs a second click to confirm. Loribus reads the whole word, changes only its own bit or byte and reads back afterwards. Slope and offset share one address (825B), as do par. 7 and 8 (8223): after a change the write brake (default 15 min) applies to the other one too.",
  "Schrijven staat uit. Zet eerst": "Writing is off. First turn on",
  "Bediening → Schrijven naar Loria toestaan": "Controls → Allow writing to Loria",
  "aan; dat gaat na 15 minuten vanzelf weer uit. De automaat voor par. 8 heeft dat niet nodig.": "; it switches itself off after 15 minutes. The par. 8 automation does not need it.",
  "87 825B lage byte ×10 · 0,2–1,5 · nu": "87 825B low byte ×10 · 0.2–1.5 · now",
  ". De verschuiving (par. 31, hoge byte) blijft staan.": ". The offset (par. 31, high byte) is kept.",
  "87 825B hoge byte ×10 met teken · −5 tot +5 K · nu": "87 825B high byte ×10 signed · −5 to +5 K · now",
  ". De helling (par. 30, lage byte) blijft staan.": ". The slope (par. 30, low byte) is kept.",
  "87 81AF lage byte · 30–45 °C, nooit hoger dan 45 °C · nu": "87 81AF low byte · 30–45 °C, never above 45 °C · now",
  ". Lager dan wat de stooklijn vraagt topt de verwarming af (bij helling 0,6 en −10 °C buiten ongeveer 37–38 °C). De melding \"aanvoer te warm\" schuift mee.": ". Lower than the heating curve asks caps the heating (at slope 0.6 and −10 °C outdoor about 37–38 °C). The \"supply too hot\" alert moves along.",
  "87 8223 bit 2 · Verboden = het element mag niet bijspringen voor de verwarming.": "87 8223 bit 2 · Prohibited = the element may not assist the heating.",
  "87 8223 bit 1 · Verboden = het element mag niet bijspringen voor tapwater. Dat blokkeert ook de antilegionellacyclus (par. 73).": "87 8223 bit 1 · Prohibited = the element may not assist hot water. This also blocks the anti-legionella cycle (par. 73).",
  "87 81E7 lage byte · Automatisch = de verwarming gaat in stand-by als het buiten warmer is dan par. 72 (nu": "87 81E7 low byte · Automatic = heating goes to standby when it is warmer outdoors than par. 72 (now",
  "). Par. 72 blijft staan.": "). Par. 72 is kept.",
  "87 8185 lage byte (00 / FF) · Elke vrijdag om 03:00 warmt het elektrische element het tapwater extra op. Vereist par. 8 = Toegestaan; anders geeft de Loria na 3 mislukte pogingen fout 148 (handleiding Loria duo 6000).": "87 8185 low byte (00 / FF) · Every Friday at 03:00 the electric element heats the hot water extra. Requires par. 8 = Allowed; otherwise the Loria gives fault 148 after 3 failed attempts (Loria duo 6000 manual).",
  "Alleen als par. 73 aan staat en par. 8 op Verboden: Loribus zet par. 8 vrijdag om 02:30 op Toegestaan en na de cyclus weer op Verboden. Terug vanaf 04:00 als tapwaterlading, element vat en bijverwarming 15 min uit zijn, anders vanaf 06:00, uiterlijk 09:00 (klok van de Loria). Werkt ook als \"Schrijven toestaan\" uit staat. Twee EEPROM-schrijfacties per week.": "Only if par. 73 is on and par. 8 is Prohibited: Loribus sets par. 8 to Allowed on Friday at 02:30 and back to Prohibited after the cycle. Back from 04:00 if hot water charging, tank element and backup heater have been off for 15 min, otherwise from 06:00, at the latest 09:00 (Loria clock). Also works when \"Allow writing\" is off. Two EEPROM writes per week.",
  "Kamersetpoint comfort in °C": "Comfort room setpoint in °C",
  "Kamersetpoint eco in °C": "Eco room setpoint in °C",
  "Bedrijfsstand tapwater": "Hot water operating mode",
  "Comfort-temperatuur tapwater": "Comfort hot water temperature",
  "Eco-temperatuur tapwater": "Eco hot water temperature",
  "Pauze in minuten": "Pause in minutes",
  "Leidend programma": "Leading schedule",
  "Gewenste aanvoer ×10 (werkgeheugen)": "Requested supply ×10 (working memory)",
  "Vraag CV (lage byte)": "Heating demand (low byte)",
  "Actief kamersetpoint": "Active room setpoint",
  "Gewenste aanvoer (Info 4)": "Requested supply (Info 4)",
  "Kopie van F275": "Copy of F275",
  "Stooklijn helling": "Heating curve slope",
  "Stooklijn verschuiving": "Heating curve offset",
  "Max. aanvoertemperatuur": "Max. supply temperature",
  "Par. 7": "Par. 7",
  "Par. 8": "Par. 8",
  "Par. 71": "Par. 71",
  "Par. 73": "Par. 73",
  "Klok Loria {0} · netwerktijd {1} · wijkt {2} min af. De programma's volgen de klok van de Loria; zet de klok op het display gelijk, of test Expert → gebied C4 met waarde \"nu\".": "Loria clock {0} · network time {1} · off by {2} min. The schedules follow the Loria clock; set the clock on the display, or test Expert → area C4 with value \"now\".",
  "par. 36 = {0} °C/h": "par. 36 = {0} °C/h",
  "Pauze loopt nog {0} min ({1}).": "Pause runs for another {0} min ({1}).",
  "Doel: runs van minimaal {0} min. Na elke pendelrem-pauze meet Loribus de volgende run: te kort → pauze langer (max. ×1,5 en +15 min per keer), ruim te lang (> 1,5 × doel) → 10 % korter. Runs met tapwater of ontdooien tellen niet mee.": "Goal: runs of at least {0} min. After each anti-cycling pause Loribus measures the next run: too short → longer pause (max. ×1.5 and +15 min each time), well too long (> 1.5 × goal) → 10 % shorter. Runs with hot water or defrosting do not count.",
  "Programma nog niet gelezen.": "Schedule not read yet.",
  "Per kwartier. Leeg blok = –. Blokken van voren af vullen en niet laten overlappen. Schrijven zet alleen het werkgeheugen; het display blijft de oude tijden tonen.": "Per quarter hour. Empty block = –. Fill blocks from the front and do not let them overlap. Writing only sets working memory; the display keeps showing the old times.",
  "{0}, blok {1}: vul begin én einde in (of beide –).": "{0}, block {1}: fill in both start and end (or both –).",
  "{0}, blok {1}: vul de blokken van voren af.": "{0}, block {1}: fill the blocks from the front.",
  "{0}, blok {1}: het einde moet na het begin liggen.": "{0}, block {1}: the end must be after the start.",
  "{0}, blok {1}: overlapt met het vorige blok.": "{0}, block {1}: overlaps the previous block.",
  "ontdooien herkend aan de vraag van het verwarmingskanaal (FCD0)": "defrost detected from the heating channel demand (FCD0)",
  "ontdooien herkend aan koudemiddel en ΔT": "defrost detected from refrigerant and ΔT",
  "{0} u": "{0} h",
  "loribus/invoer/kamertemp_min; zonder invoer telt dit niet.": "loribus/invoer/kamertemp_min; ignored without input.",
  "loribus/invoer/net_vermogen, negatief = teruglevering.": "loribus/invoer/net_vermogen, negative = export.",
  'Bij {0} per jaar nog ruim {1} jaar (voorzichtige schatting). Geteld sinds versie 1.13.': 'At {0} per year still well over {1} years (cautious estimate). Counted since version 1.13.',
  'Elke wijziging herschrijft een EEPROM-pagina van 32 bytes in de regelaar (ATxmega128D3: 30.000–80.000 cycli, Loribus rekent met 50.000).': 'Every change rewrites a 32-byte EEPROM page in the controller (ATxmega128D3: 30,000–80,000 cycles, Loribus assumes 50,000).',
  'De vaak gebruikte instellingen delen één pagina (87 8240–825F), ook wijzigingen op het display.': 'The frequently used settings share one page (87 8240–825F), including changes on the display.',
  'Doel 20 jaar: hooguit 2.500 schrijfacties per jaar, ongeveer 7 per dag.': 'Goal 20 years: at most 2,500 writes per year, about 7 per day.',
  "Pauzes en weekprogramma's gaan via het werkgeheugen en slijten niets. Elke schrijfactie wordt eerst gelezen en overgeslagen als de waarde al klopt.": 'Pauses and weekly schedules use working memory and cause no wear. Every write is read first and skipped if the value is already correct.',
  // ---- 1.18.19: afwijkingsdetectie
  'Afwijkingsdetectie': 'Anomaly detection', 'Afwijkingsdetectie aan of uit': 'Anomaly detection on or off',
  'Loribus leert 14 dagen hoe jouw installatie normaal werkt (per pompstand en per buitentemperatuur) en meldt het als dat blijvend verandert. Alleen lezen.':
    'Loribus learns for 14 days how your system normally behaves (per pump setting and outdoor temperature) and reports lasting changes. Read only.',
  'Opnieuw leren': 'Learn again', 'Zeker? Klik nogmaals': 'Sure? Click again', 'Opnieuw leren gestart (14 dagen).': 'Learning restarted (14 days).',
  'Afwijkingsdetectie aan.': 'Anomaly detection on.', 'Afwijkingsdetectie uit.': 'Anomaly detection off.',
  'Controle': 'Check', 'Normaal': 'Normal',
  'leert': 'learning', 'normaal': 'normal', 'afwijking': 'anomaly', 'te weinig gegevens': 'not enough data',
  'Debiet (pompstand {0})': 'Flow (pump setting {0})', 'Warmte per % compressorlast ({0})': 'Heat per % compressor load ({0})',
  'Warmte per % compressorlast': 'Heat per % compressor load', 'Ontdooicycli per dag ({0})': 'Defrost cycles per day ({0})', 'Ontdooicycli per dag': 'Defrost cycles per day',
  'onder −6 °C': 'below −6 °C', 'boven 15 °C': 'above 15 °C',
  'Uitgeschakeld: er wordt niet geleerd en niet gemeld.': 'Switched off: no learning and no alerts.',
  'Leert tot {0}. Ontdooien vergelijkt met de dagtotalen van vóór de laatste 7 dagen.': 'Learning until {0}. Defrosting is compared with the daily totals before the last 7 days.',
  'Normaal vastgelegd. Na onderhoud (filter schoon, koudemiddel bijgevuld): opnieuw leren.': 'Normal recorded. After maintenance (filter cleaned, refrigerant topped up): learn again.',
  'Afwijking gedrag': 'Behaviour anomaly',
};
/* Loribus webinterface – live via WebSocket, historie via binaire API, grafieken op canvas (geen externe bibliotheken) */
'use strict';
(() => {
const DEMO = /[?&]demo\b/.test(location.search) || window.LORIBUS_DEMO === true;
const $ = id => document.getElementById(id);
const css = n => getComputedStyle(document.documentElement).getPropertyValue(n).trim();
/* ---------------------------------------------------------------- taal (NL / EN) */
let LANG = 'nl';
try { LANG = localStorage.getItem('loribus_lang') === 'en' ? 'en' : 'nl'; } catch (_) {}
let LOC = LANG === 'en' ? 'en-GB' : 'nl-NL';
const EN = window.LORIBUS_EN || {};
// T('tekst met {0}', a): vertaalt (bij Engels) en vult waarden in
const T = (s, ...a) => String((LANG === 'en' && EN[s] !== undefined) ? EN[s] : s).replace(/\{(\d)\}/g, (_, i) => a[+i]);
const NL = (v, d = 1) => (v == null || !isFinite(v)) ? '–' : Number(v).toLocaleString(LOC, {minimumFractionDigits: d, maximumFractionDigits: d});
const esc = s => String(s ?? '').replace(/[&<>"]/g, c => ({'&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;'}[c]));
const MONTHS_NL = ['jan', 'feb', 'mrt', 'apr', 'mei', 'jun', 'jul', 'aug', 'sep', 'okt', 'nov', 'dec'];
const MONTHS_EN = ['Jan', 'Feb', 'Mar', 'Apr', 'May', 'Jun', 'Jul', 'Aug', 'Sep', 'Oct', 'Nov', 'Dec'];
let MONTHS = LANG === 'en' ? MONTHS_EN : MONTHS_NL;
// teksten van Loribus zelf (fase, meldingen, registers) vertalen
const TX = s => {
  if (LANG !== 'en' || s == null) return s;
  if (EN[s] !== undefined) return EN[s];
  return String(s)
    .replace(/^geen antwoord sinds (\d+) minuten$/, 'no answer for $1 minutes')
    .replace(/^(\d+) keer vandaag, grens (\d+)$/, '$1 times today, limit $2')
    .replace(/^(\d+) starts vandaag, grens (\d+)$/, '$1 starts today, limit $2')
    .replace(/, grens /, ', limit ')
    .replace(/^versie (.+) werkte niet; terug naar (.+)$/, 'version $1 failed; back to $2')
    .replace(/^nieuwe versie werkte niet; terug naar (.+)$/, 'new version failed; back to $1');
};
let S = null;                 // laatste toestand
let recent = [];              // 5-minuutwaarden
let days = [];                // dagtotalen
let view = 'overzicht';

/* ================================================================ API */
async function api(path, body) {
  if (DEMO) return Demo.api(path, body);
  const opt = body === undefined ? {} : {method: 'POST', headers: {'Content-Type': 'application/json'}, body: JSON.stringify(body)};
  const r = await fetch(path, opt);
  const ct = r.headers.get('content-type') || '';
  const data = ct.includes('json') ? await r.json() : (ct.includes('octet') ? await r.arrayBuffer() : await r.text());
  if (!r.ok) throw new Error((data && data.error) || ('HTTP ' + r.status));
  return data;
}
function banner(msg, bad) {
  const b = $('banner');
  if (!msg) { b.hidden = true; return; }
  b.textContent = msg; b.className = 'banner' + (bad ? ' bad' : ''); b.hidden = false;
  clearTimeout(banner.t); banner.t = setTimeout(() => b.hidden = true, 7000);
}

/* ================================================================ live-verbinding */
let ws, wsRetry = 1000;
function connect() {
  if (DEMO) { Demo.start(); return; }
  ws = new WebSocket((location.protocol === 'https:' ? 'wss://' : 'ws://') + location.host + '/ws');
  ws.onopen = () => { wsRetry = 1000; };
  ws.onmessage = e => { try { onMsg(JSON.parse(e.data)); } catch (err) { console.warn(err); } };
  ws.onclose = () => { setChipsOffline(); setTimeout(connect, wsRetry); wsRetry = Math.min(wsRetry * 2, 15000); };
}
function onMsg(m) {
  if (m.type === 'log') { logRaw = String(m.lines || '').split('\n').filter(Boolean); showLog(); return; }
  if (m.type === 'logline') { appendLog(m.line); return; }
  if (m.v) { if (typeof m.today === 'string') m.today = JSON.parse(m.today); if (typeof m.alerts === 'string') m.alerts = JSON.parse(m.alerts); S = m; render(); }
}
/* ---- logboek: Loribus schrijft het in het Nederlands; in het Engels vertaalt de pagina elke regel (1.18.19)
   met web/log_en.json (sjablonen per printf-tekst uit de firmware; tools/embed_web.py meldt ontbrekende). */
let logRaw = [], LOGEN = null, logPats = null;
async function loadLogEn() {
  if (LOGEN || LANG !== 'en') return;
  try { LOGEN = window.LORIBUS_LOG_EN || await (await fetch('log_en.json', {cache: 'no-cache'})).json(); } catch (_) { return; }
  const spec = /%[-+ 0#]*\d*(?:\.\d+)?(?:l|ll|h)?[diuxXfgcs%]/g, rx = t => t.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
  logPats = Object.entries(LOGEN.msgs).sort((a, b) => b[0].length - a[0].length).map(([nl, en]) => {
    const parts = nl.split(spec);
    return {re: new RegExp('^' + parts.map(rx).join('(.*?)') + '$'), en: en.split(spec)};
  });
  showLog();
}
function trLogArg(a) { const f = /^Er(\d+) – /.exec(a); return f && FAULTS ? faultLine(+f[1]) : LOGEN.args[a] ?? TX(a); }
function trLogLine(line) {
  if (LANG !== 'en' || !logPats) return line;
  const m = /^(\S+) ([IWE]) \[([^\]]+)\] (.*)$/.exec(line);
  if (!m) return line;
  const tag = LOGEN.tags[m[3]] || m[3];
  for (const p of logPats) {
    const r = p.re.exec(m[4]);
    if (r) return `${m[1]} ${m[2]} [${tag}] ` + p.en.map((t, i) => t + (i < p.en.length - 1 ? trLogArg(r[i + 1]) : '')).join('');
  }
  return `${m[1]} ${m[2]} [${tag}] ${m[4]}`;
}
function showLog() { $('log').textContent = logRaw.map(trLogLine).join('\n') + (logRaw.length ? '\n' : ''); scrollLog(); }
function appendLog(line) {
  logRaw.push(line);
  if (logRaw.length > 600) logRaw = logRaw.slice(-500);
  const el = $('log');
  el.textContent += trLogLine(line) + '\n';
  if (el.textContent.length > 60000) el.textContent = el.textContent.slice(-50000);
  scrollLog();
}
function scrollLog() { if ($('logFollow').checked) $('log').scrollTop = $('log').scrollHeight; }

/* ================================================================ weergave toestand */
function chip(cls, txt) { return `<span class="chip ${cls}">${esc(txt)}</span>`; }
function setChipsOffline() { $('chips').innerHTML = chip('bad', T('Geen verbinding met Loribus')); }
function render() {
  const v = S.v, d = S.d, sys = S.sys;
  const t = S.today || {};
  const al = S.alerts || [];
  $('chips').innerHTML =
    chip(S.online ? 'ok' : 'bad', S.online ? 'Loria online' : 'Loria offline') +
    chip(sys.ap ? 'warn' : (sys.rssi ? 'ok' : 'bad'), sys.ap ? T('Noodnetwerk') : `WiFi ${sys.rssi} dBm`) +
    (sys.mqtt_on ? chip(sys.mqtt ? 'ok' : 'bad', sys.mqtt ? 'MQTT' : T('MQTT weg')) : chip('off', T('MQTT uit'))) +
    (sys.time_ok ? '' : chip('warn', T('Tijd onbekend'))) +
    (S.write ? chip('warn', T('Schrijven aan ({0} min)', Math.ceil(S.write_left / 60))) : '') +
    (al.length ? chip('bad', al.length === 1 ? T('1 melding') : T('{0} meldingen', al.length)) : '');
  $('alertBox').hidden = !al.length;
  $('alertList').innerHTML = al.map(a => a.id === 'storing_loria' && S.fault
    ? `<li><b>${esc(TX(a.naam))}</b> ${esc(faultLine(S.fault))} <a href="#systeem">${esc(T('alle foutcodes'))}</a></li>`
    : `<li><b>${esc(TX(a.naam))}</b> ${esc(TX(a.tekst))}</li>`).join('');
  // fase
  const ph = $('phase');
  ph.className = 'phase ' + (!S.online ? 'off' : S.sww ? 'dhw' : (v.fase === 3 || v.fase === 2) ? 'heat' : 'idle');
  $('faseTxt').textContent = S.online ? TX(S.fase) : T('Geen verbinding met de Loria');
  $('flags').innerHTML = (S.comp ? chip('ok', T('Compressor draait')) : chip('off', T('Compressor uit'))) +
    (S.sww ? chip('warn', T('Tapwater')) : '') + (S.defrost ? chip('warn', T('Ontdooien')) : '') +
    (S.fault ? chip('bad', 'Er' + S.fault) : '') +
    (d.heater ? chip('warn', T('Bijverwarming aan')) : '') + (d.boost ? chip('warn', T('Boost tapwater')) : '') + (d.emergency ? chip('bad', T('Noodbedrijf')) : '') +
    (S.pz && S.pz.active ? chip('warn', T('Pauze nog {0} min', Math.ceil(S.pz.remain_s / 60))) : '') +
    (v.klok != null ? chip('off', T('Loria-klok {0}', fmtClock(v.klok))) : '');
  renderPz();
  const TT = (id, x, dec, unit) => { $(id).innerHTML = x == null || !isFinite(x) ? '–' : `${NL(x, dec)}<span class="u">${unit}</span>`; };
  TT('t_aanvoer', v.aanvoer, 1, '°C'); TT('t_retour', v.retour, 1, '°C'); TT('t_tapwater', v.tapwater, 1, '°C');
  TT('t_debiet', v.debiet, 1, 'L/min'); TT('t_pth', d.p_th, 2, 'kW');
  const copOn = S.cop_on !== false;   // oudere firmware zonder deze instelling: altijd tonen
  if (render.copOn !== copOn) { render.copOn = copOn; applyCop(); }
  $('t_doel').textContent = NL(v.aanvoerdoel, 1) + ' °C';
  $('t_dt').textContent = NL(d.delta_t, 2) + ' K';
  $('t_swwset').textContent = NL(v.sww_setpoint, 1) + ' °C';
  $('t_pomp').textContent = v.pompsnelheid == null ? '–' : NL(v.pompsnelheid, 0) + ' %';
  // zonder stroommeting: de eigen warmteafgifte van de Loria als tweede bron (CV of tapwater)
  // 1.18: warmte nu = meting van de Loria (FCD0 + FCD4); debiet × ΔT ter vergelijking
  $('t_pthcalc').textContent = S.defrost ? T('ontdooien') : d.p_th_src === 'loria' ? (d.p_th_flow != null ? T('Loria · debiet × ΔT {0} kW', NL(d.p_th_flow, 2)) : T('volgens de Loria')) : T('debiet × ΔT');
  $('t_pel').textContent = d.p_el == null ? T('onbekend') : NL(d.p_el, 0) + ' W';
  // COP: gemeten als er stroomgegevens zijn, anders de schatting (duidelijk als geschat gemarkeerd)
  const measured = copOn && d.cop != null;
  $('t_coplbl').textContent = measured ? T('COP') : T('COP (geschat)');
  TT('t_cop', measured ? d.cop : d.cop_est, measured ? 2 : 1, '');
  $('t_copnote').textContent = measured ? (d.cop_est != null ? T('gemeten · geschat {0}', NL(d.cop_est, 1)) : T('gemeten')) :
    !S.comp ? T('compressor uit') : S.defrost ? T('ontdooien') : d.cop_est == null ? T('geen schatting') :
    T('schatting: {0} × Carnot', NL(d.cop_est_factor ?? 0.45, 2)) + (copOn ? ' · ' + T('wacht op stroomgegevens') : '');
  const heat = (t.heat_cv || 0) + (t.heat_sww || 0);
  $('t_today').innerHTML = `${NL(heat, 1)}<span class="u">kWh</span>` + (t.yest_heat != null ? `<span class="yest">${esc(T('gisteren {0}', NL(t.yest_heat, 1) + ' kWh'))}</span>` : '');
  drawHp(v, d);
  drawSchema(v, d);
  // tegel kamer
  $('t_kamer').innerHTML = v.gewenste_kamer == null ? '–' : `${NL(v.gewenste_kamer, 1)}<span class="u">°C</span>`;
  $('t_kamernote').textContent = v.gemeten_kamer != null ? T('gemeten {0}', NL(v.gemeten_kamer, 1) + ' °C') : (v.kamer_eco != null ? T('setpoint · eco {0}', NL(v.kamer_eco, 1) + ' °C') : T('setpoint comfort'));
  renderCtl();
  renderLife();
  renderComp();
  $('t_todaysplit').textContent = T('CV {0} · tapw. {1} · {2} starts · {3}× ontdooid', NL(t.heat_cv, 1), NL(t.heat_sww, 1), d.starts, d.defrosts ?? 0) +
    (d.heater_kwh > 0 ? T(' · bijverw. {0} kWh', NL(d.heater_kwh, 2)) : '');
  renderScop();
  renderAnom();
  renderFaults();
  // 1.14.2: comfort = 87 8247 (kamer_comfort); het actieve setpoint (C6150F, gewenste_kamer) apart
  $('curRoom').textContent = v.kamer_comfort == null ? '–' : NL(v.kamer_comfort, 1) + ' °C';
  $('curAct').textContent = v.gewenste_kamer == null ? '–' : NL(v.gewenste_kamer, 1) + ' °C';
  $('spWarn').textContent = v.kamer_comfort != null && v.kamer_comfort > 22 ? T(' Let op: comfort staat hoger dan 22 °C.') : '';
  $('measRoom').textContent = v.gemeten_kamer != null ? T(' Gemeten in de kamer: {0}.', NL(v.gemeten_kamer, 1) + ' °C') : '';
  if (document.activeElement !== $('spVal') && v.kamer_comfort != null && !render.spTouched) $('spVal').value = v.kamer_comfort;
  $('ledSw').checked = S.leds;
  $('writeSw').checked = S.write;
  $('writeNote').textContent = S.write ? T('Staat AAN, gaat over {0} min vanzelf uit.', Math.ceil(S.write_left / 60)) : T('Staat na elke herstart uit en gaat na 15 minuten vanzelf uit.');
  $('ver').textContent = sys.version;
  $('clock').textContent = S.t > 1.7e9 ? new Date(S.t * 1000).toLocaleString(LOC, {dateStyle: 'medium', timeStyle: 'short'}) : T('tijd onbekend');
  if (view === 'systeem') { renderSystem(); loadCtl().then(renderLife); }   // 1.18.17: levensduur staat hier
  if (view === 'registers') renderWatch();
  if (view === 'overzicht') { const k = new Date().getMinutes(); if (render.useMin !== k) { render.useMin = k; drawUse(); } }
  // nieuw 5-minuutpunt? dan grafiek bijwerken
  if (S.t && recent.length && S.t - recent[recent.length - 1].t > 330) loadRecent();
}
// COP aan/uit: tegel, grafiekreeksen, trendkeuzes en tabelkolommen
function applyCop() {
  const on = render.copOn !== false;
  $('t_pelnote').hidden = !on;   // COP-tegel blijft zichtbaar (1.18): zonder stroommeting met de geschatte COP
  $('t_pthcalc').hidden = on;
  document.querySelectorAll('#tMetric option[value="elec"], #tMetric option[value="cop"]').forEach(o => { o.hidden = o.disabled = !on; });
  if (!on && (tMetric === 'elec' || tMetric === 'cop')) { tMetric = 'heat'; $('tMetric').value = 'heat'; }
  drawUse(); drawRecent(); if (view === 'trends') drawTrends();
  copState();
}
// schema warmtepomp: ventilator draait met de compressor, stromende pijlen naar CV of tapwater
// Stand van het schema (overzicht en schema-pagina delen deze functie, 1.18.7)
function hpState(v, d) {
  // Standen van het schema:
  //  - Loria offline              : alles grijs en stil
  //  - Rust (fase 1)              : alles stil, ook als de pomp nadraait (er wordt geen warmte gemaakt)
  //  - voorbereiden (fase 2 / 6)  : pomp draait, nog geen warmte -> grijze, rustige stroming naar CV of boiler
  //  - Verwarmen / Tapwater (3/7) : stroming met kleur (aanvoer rood, retour blauw) zolang er warmte wordt gemaakt
  //  - Ontdooien                  : stroming via de verwarming, kleuren omgekeerd, ventilator stil, sneeuwvlok
  //  Ventilator draait alleen als de compressor draait en er niet ontdooid wordt.
  const fase = v.fase, pump = S.online && v.debiet != null && v.debiet > 1;
  const rest = fase === 1 && !S.defrost;
  const moving = pump && !rest;
  const hot = moving && (S.defrost || (d.p_th != null && d.p_th > 0.2));
  const cls = ['hp'];
  if (!S.online) cls.push('off');
  if (S.online && S.comp && !S.defrost) cls.push('on');
  if (S.online && S.defrost) cls.push('defrost');
  if (S.online && d.heater) cls.push('heat-el');
  if (S.online && d.dhw_el) cls.push('dhw-el');   // 1.18.20: element in het vat (87 F68A ≠ 0)
  // Klepstand: sinds 1.18.11 uit 87 F622 (1 = verwarming, 2 = vat; sterk, bevestiging in normaal bedrijf open).
  // Zonder die waarde afgeleid: bij ontdooien (voor zover bekend) via de verwarming, anders volgens de fase.
  const valve = v.klepstand === 1 || v.klepstand === 2 ? v.klepstand : null;
  const toDhw = valve != null ? valve === 2 : (fase === 6 || fase === 7 || S.sww) && !S.defrost;
  if (moving) cls.push(toDhw ? 'flow-dhw' : 'flow-cv', hot ? 'hot' : 'cold');
  return {cls, toDhw, hot, moving, valveRead: valve != null};
}
const degC = x => x == null || !isFinite(x) ? '–' : NL(x, 1) + ' °C';
function drawHp(v, d) {
  const {cls, toDhw, hot} = hpState(v, d);
  $('hp').setAttribute('class', cls.join(' '));
  const deg = degC;
  $('hpOut').textContent = deg(v.buiten);
  $('hpSup').textContent = deg(v.aanvoer);
  $('hpRet').textContent = deg(v.retour);
  $('hpCv').textContent = !S.online ? '–' : hot && !toDhw && !S.defrost ? NL(d.p_th, 1) + ' kW' : T('kamer {0}', deg(v.gewenste_kamer));
  $('hpDhw').textContent = deg(v.tapwater) + (S.online && hot && toDhw && d.p_th != null ? ' · ' + NL(d.p_th, 1) + ' kW' : '');
  // vulling boiler: hoger naarmate het tapwater warmer is (25..60 °C)
  const f = v.tapwater == null ? 0 : Math.max(0.08, Math.min(1, (v.tapwater - 25) / 35));
  const h = Math.round(58 * f);
  $('hpFill').setAttribute('y', 102 + 58 - h); $('hpFill').setAttribute('height', h);
}
// schema-pagina (1.18.7, nagekeken in 1.18.8 en 1.18.9, extra waarden in 1.18.10): opbouw volgens handleiding en onderdelenlijst, live waarden; klassen zoals #hp
// Pompblok (pomp + driewegklep) waarschijnlijk in de retour; splitsing naar verwarming/vat na de aanvoervoeler.
// Bijverwarming 3 kW: licht op zodra de Loria haar aan meldt (C6 72D6), ook bij par. 7 = verboden (beveiligingen).
// Element tapwater 1,6 kW: licht op als 87 F68A aan meldt (1.18.11, sterk; bevestiging in normaal bedrijf open).
function drawSchema(v, d) {
  if (view !== 'schema' || !S) return;
  const {cls, toDhw, hot, valveRead} = hpState(v, d);
  $('sc').setAttribute('class', cls.concat('schema').join(' '));
  const deg = degC, num = (x, n, u) => x == null || !isFinite(x) ? '–' : NL(x, n) + (u ? ' ' + u : '');
  const parTxt = x => x === 1 ? T('verboden') : x === 0 ? T('toegestaan') : '–';
  const elCv = !!(S.online && d.heater);
  $('scElCv').setAttribute('class', 'elem' + (elCv ? ' on' : v.par7 === 1 ? ' forbid' : ''));
  const elDhw = !!(S.online && d.dhw_el);
  $('scElDhw').setAttribute('class', 'elem' + (elDhw ? ' on' : v.par8 === 1 ? ' forbid' : ''));
  $('scElDhwT').textContent = !S.online || v.element_tapwater == null ? T('1,6 kW · niet uitgelezen') : elDhw ? T('1,6 kW · aan') : T('1,6 kW · uit');
  // COP en elektrisch vermogen (1.18.10): gemeten als er stroommeting is, anders de schatting (warmte ÷ geschatte COP)
  const copMeas = S.cop_on !== false && d.cop != null, cop = copMeas ? NL(d.cop, 2) : d.cop_est != null ? '≈ ' + NL(d.cop_est, 1) : null;
  const pelEst = S.comp && !S.defrost && d.p_th != null && d.cop_est ? d.p_th / d.cop_est : null;
  const modeTxt = m => MODE_NAME[m] === undefined ? null : m === 4 ? 'PROG' : T(MODE_NAME[m]).toLowerCase();
  const pth = d.p_th != null && isFinite(d.p_th) ? NL(d.p_th, 1) + ' kW' : '–';
  $('scOut').textContent = T('buiten {0}', deg(v.buiten));
  $('scOdu').textContent = T('luchtvoeler {0}', deg(v.buitenunit));
  $('scComp').textContent = !S.online ? '–' : S.comp ? T('compressor {0}', num(v.compressor_last, 0, '%')) : T('compressor uit');
  $('scPel').textContent = !S.online ? '–' : (d.p_el != null ? T('elektrisch {0}', NL(d.p_el / 1000, 2) + ' kW') : pelEst != null ? T('elektrisch {0}', '≈ ' + NL(pelEst, 2) + ' kW') : T('elektrisch –'))
    + (cop && S.comp && !S.defrost ? ' · ' + T('COP {0}', cop) : '');
  $('scCond').textContent = deg(v.koudemiddel);
  $('scSup').textContent = v.aanvoerdoel != null ? T('aanvoer {0} · doel {1}', deg(v.aanvoer), deg(v.aanvoerdoel)) : T('aanvoer {0}', deg(v.aanvoer));
  $('scRet').textContent = T('retour {0}', deg(v.retour));
  $('scFlow').textContent = num(v.debiet, 1, 'L/min') + (S.online && v.debiet > 1 && d.delta_t != null ? ' · ' + T('ΔT {0}', NL(d.delta_t, 1) + ' K') : '');
  $('scPump').textContent = T('pomp {0}', num(v.pompsnelheid, 0, '%')) + (v.pompstand != null ? ' · ' + T('stand {0}', v.pompstand) : '');
  $('scValve').textContent = !S.online ? '–' : (toDhw ? T('klep: vat') : T('klep: verwarming')) + (valveRead ? '' : ' ' + T('(afgeleid)'));
  $('scP7').textContent = (elCv ? T('aan · par. 7: {0}', parTxt(v.par7)) : T('par. 7: {0}', parTxt(v.par7)))
    + (d.heater_kwh > 0 ? ' · ' + T('vandaag {0} kWh', NL(d.heater_kwh, 2)) : '');
  $('scP8').textContent = T('par. 8: {0}', parTxt(v.par8));
  $('scDhwT').textContent = modeTxt(v.modus_tapwater) ? T('Vat 190 L · {0}', modeTxt(v.modus_tapwater)) : T('Vat 190 L');
  $('scDhw').textContent = deg(v.tapwater) + (v.sww_setpoint != null ? ' · ' + T('doel {0}', deg(v.sww_setpoint)) : '') + (S.online && hot && toDhw ? ' · ' + pth : '');
  $('scCvMode').textContent = modeTxt(v.modus_cv) ? T('modus {0}', modeTxt(v.modus_cv)) : '–';
  $('scRoom').textContent = v.gemeten_kamer != null ? T('kamer {0}', deg(v.gemeten_kamer)) : T('doel {0}', deg(v.gewenste_kamer));
  $('scCvP').textContent = !S.online ? '–' : S.defrost ? T('ontdooien') : hot && !toDhw ? pth : T('geen warmte');
  const f = v.tapwater == null ? 0 : Math.max(0.08, Math.min(1, (v.tapwater - 25) / 35)), h = Math.round(166 * f);
  $('scFill').setAttribute('y', 478 - h); $('scFill').setAttribute('height', h);
  // statusregel: alleen wat niet al in het schema staat (warmte en COP staan bij de onderdelen)
  $('scState').textContent = !S.online ? T('Geen verbinding met de Loria') :
    [TX(S.fase), S.comp ? T('compressor aan') : T('compressor uit'), d.heater ? T('bijverwarming aan') : null, d.dhw_el ? T('element vat aan') : null, d.emergency ? T('Noodbedrijf') : null,
     d.boost ? T('Boost tapwater') : null, S.pz && S.pz.active ? T('Pauze nog {0} min', Math.ceil(S.pz.remain_s / 60)) : null].filter(Boolean).join(' · ');
  $('sct_buiten').textContent = deg(v.buiten);
  $('sct_odu').textContent = deg(v.buitenunit);
  $('sct_cond').textContent = deg(v.koudemiddel);
  $('sct_sup').textContent = deg(v.aanvoer) + (v.aanvoerdoel != null ? ' · ' + deg(v.aanvoerdoel) : '');
  $('sct_ret').textContent = deg(v.retour);
  $('sct_dhw').textContent = deg(v.tapwater) + (v.sww_setpoint != null ? ' · ' + deg(v.sww_setpoint) : '');
  $('sct_flow').textContent = num(v.debiet, 1, 'L/min');
  $('sct_pump').textContent = num(v.pompsnelheid, 0, '%') + (v.pompstand != null ? ' · ' + v.pompstand : '');
  $('sct_valve').textContent = !S.online ? '–' : toDhw ? T('vat') : T('verwarming');
  $('sct_elcv').textContent = (d.heater ? T('aan') : T('uit')) + ' · ' + parTxt(v.par7);
  $('sct_eldhw').textContent = (S.online && v.element_tapwater != null ? (d.dhw_el ? T('aan') : T('uit')) : '–') + ' · ' + parTxt(v.par8);
  $('sct_room').textContent = (v.gemeten_kamer != null ? deg(v.gemeten_kamer) : '–') + ' · ' + deg(v.gewenste_kamer);
}
function fmtClock(c) { c = Math.round(c); return String(Math.floor(c / 100)).padStart(2, '0') + ':' + String(c % 100).padStart(2, '0'); }

/* ================================================================ grafiekmotor */
const charts = {};
function niceTicks(min, max, n = 5) {
  if (!isFinite(min) || !isFinite(max)) { min = 0; max = 1; }
  if (min === max) { min -= 1; max += 1; }
  const span = max - min, step0 = span / n, mag = Math.pow(10, Math.floor(Math.log10(step0)));
  const step = [1, 2, 2.5, 5, 10].map(f => f * mag).find(s => s >= step0) || 10 * mag;
  const lo = Math.floor(min / step) * step, hi = Math.ceil(max / step) * step;
  const ticks = [];
  for (let v = lo; v <= hi + step / 2; v += step) ticks.push(+v.toFixed(10));
  return {lo, hi, ticks, step};
}
// gewenste hoogte (CSS-pixels) één keer uit het height-attribuut halen en bewaren:
// cv.height wordt hieronder op schermpixels gezet, en bij in-/uitzoomen verandert devicePixelRatio
function cvHeight(cv) {
  if (!cv.dataset.h) cv.dataset.h = cv.getAttribute('height');
  return +cv.dataset.h;
}
function drawChart(id, cfg) {
  const cv = $(id); charts[id] = cfg; cfg.cv = cv;
  const dpr = window.devicePixelRatio || 1;
  const W = cv.clientWidth, H = cvHeight(cv);
  cv.style.height = H + 'px';
  cv.width = Math.round(W * dpr); cv.height = Math.round(H * dpr);
  const g = cv.getContext('2d'); g.setTransform(dpr, 0, 0, dpr, 0, 0); g.clearRect(0, 0, W, H);
  const ink = css('--muted'), grid = css('--line'), font = '11px ' + css('--sans');
  g.font = font;
  const vis = cfg.series.filter(s => !s.hidden);
  const hasR = vis.some(s => s.axis === 'r');
  const L = 46, R = hasR ? 46 : 12, Tp = cfg.yUnit ? 20 : 10, B = 24;
  const pw = Math.max(10, W - L - R), ph = H - Tp - B;
  cfg.box = {L, R, Tp, B, pw, ph, W, H};
  const n = cfg.x.length;
  if (!n) { g.fillStyle = ink; g.textAlign = 'center'; g.fillText(T('Nog geen gegevens'), W / 2, H / 2); return; }
  const range = (axis) => {
    let mn = Infinity, mx = -Infinity;
    const ser = vis.filter(s => (s.axis || 'l') === axis);
    if (cfg.type === 'bar' && axis === 'l') {
      for (let i = 0; i < n; i++) {
        const stacks = {};
        ser.forEach(s => { const v = s.data[i]; if (v == null || !isFinite(v)) return; if (s.line) { mn = Math.min(mn, v); mx = Math.max(mx, v); return; }
          const k = s.stack || s.name; stacks[k] = (stacks[k] || 0) + v; });
        Object.values(stacks).forEach(v => { mn = Math.min(mn, v); mx = Math.max(mx, v); });
      }
      mn = Math.min(0, mn);
    } else ser.forEach(s => s.data.forEach(v => { if (v != null && isFinite(v)) { mn = Math.min(mn, v); mx = Math.max(mx, v); } }));
    if (cfg.zero && axis === 'l') mn = Math.min(0, mn);
    if (!isFinite(mn)) { mn = 0; mx = 1; }
    const pad = (mx - mn) * 0.05;
    return niceTicks((cfg.type === 'bar' || cfg.zero) && mn >= 0 ? mn : mn - pad, mx + pad);
  };
  const yl = range('l'), yr = hasR ? range('r') : null;
  const Y = (v, ax) => { const a = ax === 'r' ? yr : yl; return Tp + ph - (v - a.lo) / (a.hi - a.lo) * ph; };
  // x-schaal
  let X, bw = 0;
  if (cfg.type === 'bar') { const step = pw / n; bw = step; X = i => L + step * (i + 0.5); }
  else { const x0 = cfg.x[0], x1 = cfg.xMax ?? cfg.x[n - 1], xm = cfg.xMin ?? x0; X = i => L + (cfg.x[i] - xm) / Math.max(1, x1 - xm) * pw; cfg.xm = xm; cfg.x1 = x1; }
  cfg.X = X; cfg.bw = bw;
  // raster + y-labels
  g.strokeStyle = grid; g.lineWidth = 1; g.fillStyle = ink; g.textBaseline = 'middle';
  yl.ticks.forEach(t => { const y = Math.round(Y(t, 'l')) + .5; g.beginPath(); g.moveTo(L, y); g.lineTo(L + pw, y); g.stroke();
    g.textAlign = 'right'; g.fillText(NL(t, Number.isInteger(yl.step) ? 0 : (Number.isInteger(yl.step * 10) ? 1 : 2)), L - 6, y); });
  if (yr) yr.ticks.forEach(t => { const y = Y(t, 'r'); if (y < Tp - 1 || y > Tp + ph + 1) return; g.textAlign = 'left'; g.fillText(NL(t, Number.isInteger(yr.step) ? 0 : (Number.isInteger(yr.step * 10) ? 1 : 2)), L + pw + 6, y); });
  if (cfg.yUnit) { g.textAlign = 'left'; g.textBaseline = 'top'; g.fillText(T(cfg.yUnit), 2, 0); }
  if (cfg.y2Unit && yr) { g.textAlign = 'right'; g.textBaseline = 'top'; g.fillText(cfg.y2Unit, W - 2, 0); }
  // x-labels
  g.textBaseline = 'top'; g.textAlign = 'center';
  if (cfg.type === 'bar') {
    const every = Math.max(1, Math.ceil(n / Math.max(1, Math.floor(pw / 46))));
    for (let i = 0; i < n; i += every) g.fillText(cfg.labels[i], X(i), Tp + ph + 6);
  } else {
    const span = cfg.x1 - cfg.xm, stepH = span > 5 * 864e5 ? 24 : span > 2 * 864e5 ? 12 : span > 864e5 ? 6 : span > 12 * 36e5 ? 3 : 1;
    const st = new Date(cfg.xm); st.setMinutes(0, 0, 0); st.setHours(Math.ceil(st.getHours() / stepH) * stepH);
    let last = -1e9;
    for (let t = st.getTime(); t <= cfg.x1; t += stepH * 36e5) {
      const x = L + (t - cfg.xm) / span * pw; if (x - last < 50) continue; last = x;
      const dt = new Date(t);
      const lbl = dt.getHours() === 0 ? dt.toLocaleDateString(LOC, {day: 'numeric', month: 'short'}) : String(dt.getHours()).padStart(2, '0') + ':00';
      g.fillText(lbl, x, Tp + ph + 6);
      g.strokeStyle = grid; g.beginPath(); g.moveTo(Math.round(x) + .5, Tp); g.lineTo(Math.round(x) + .5, Tp + ph); g.stroke();
    }
  }
  // achtergrondbanden (bijv. tapwaterbedrijf)
  // aaneengesloten stukken als één vlak tekenen (geen naden); kleur pas nu opzoeken, zodat licht/donker klopt
  for (const band of cfg.bands ? [].concat(cfg.bands) : []) {
    const c = band.color; g.fillStyle = c.startsWith('--') ? css(c) : c;
    const on = band.on;
    for (let i = 0; i < n - 1; i++) {
      if (!on[i]) continue;
      let j = i; while (j + 1 < n - 1 && on[j + 1]) j++;
      const x0 = Math.floor(X(i)), x1 = Math.ceil(X(j + 1));
      g.fillRect(x0, Tp, Math.max(1, x1 - x0), ph);
      i = j;
    }
  }
  // reeksen
  if (cfg.type === 'bar') {
    const barSer = vis.filter(s => !s.line), groups = [...new Set(barSer.map(s => s.stack || s.name))];
    const gw = bw * 0.78, w = Math.max(1, gw / groups.length - (groups.length > 1 ? 1 : 0));
    for (let i = 0; i < n; i++) {
      const base = {};
      barSer.forEach(s => {
        const v = s.data[i]; if (v == null || !isFinite(v)) return;
        const k = s.stack || s.name, gi = groups.indexOf(k), b0 = base[k] || 0;
        const x = X(i) - gw / 2 + gi * (gw / groups.length);
        const y1 = Y(b0 + v, s.axis), y0 = Y(b0, s.axis);
        g.fillStyle = css(s.color); g.globalAlpha = s.alpha ?? 1;
        g.fillRect(x, Math.min(y0, y1), w, Math.max(1, Math.abs(y0 - y1)));
        g.globalAlpha = 1; base[k] = b0 + v;
      });
    }
  }
  vis.filter(s => cfg.type !== 'bar' || s.line).forEach(s => {
    const col = css(s.color); g.strokeStyle = col; g.lineWidth = s.width || 1.8; g.setLineDash(s.dash || []);
    if (s.fill) {
      g.fillStyle = col; g.globalAlpha = .14; g.beginPath(); let open = false, lastX = 0;
      for (let i = 0; i < n; i++) { const v = s.data[i]; if (v == null || !isFinite(v)) { if (open) { g.lineTo(lastX, Y(Math.max(0, yl.lo), s.axis)); g.closePath(); g.fill(); g.beginPath(); open = false; } continue; }
        const x = X(i), y = Y(v, s.axis); if (!open) { g.moveTo(x, Y(Math.max(0, yl.lo), s.axis)); g.lineTo(x, y); open = true; } else g.lineTo(x, y); lastX = x; }
      if (open) { g.lineTo(lastX, Y(Math.max(0, yl.lo), s.axis)); g.closePath(); g.fill(); }
      g.globalAlpha = 1;
    }
    g.beginPath(); let pen = false, prevT = null;
    for (let i = 0; i < n; i++) {
      const v = s.data[i];
      const gap = cfg.type !== 'bar' && prevT != null && cfg.x[i] - prevT > (cfg.maxGap || 9e5);
      if (v == null || !isFinite(v) || gap) { pen = false; if (v == null || !isFinite(v)) { prevT = cfg.x[i]; continue; } }
      const x = X(i), y = Y(v, s.axis);
      if (!pen) { g.moveTo(x, y); pen = true; } else g.lineTo(x, y);
      prevT = cfg.x[i];
      if (s.dots && cfg.type === 'bar') { g.fillStyle = col; g.fillRect(x - 2, y - 2, 4, 4); }
    }
    g.stroke(); g.setLineDash([]);
  });
  // hoverlijn
  if (cfg.hover != null) {
    const x = Math.round(X(cfg.hover)) + .5; g.strokeStyle = ink; g.globalAlpha = .5; g.beginPath(); g.moveTo(x, Tp); g.lineTo(x, Tp + ph); g.stroke(); g.globalAlpha = 1;
  }
}
function legend(id, chartId, kind) {
  const cfg = charts[chartId]; if (!cfg) return;
  $(id).innerHTML = cfg.series.map((s, i) => `<span data-i="${i}" class="${s.hidden ? 'off' : ''}" role="button" tabindex="0"><i class="${kind === 'bar' && !s.line ? 'bar' : ''}" style="background:var(${s.color})"></i>${esc(T(s.name))}</span>`).join('');
  $(id).onclick = e => { const sp = e.target.closest('span[data-i]'); if (!sp) return; const s = cfg.series[+sp.dataset.i]; s.hidden = !s.hidden; redraw(chartId); legend(id, chartId, kind); };
}
const tip = document.createElement('div'); tip.className = 'tip'; tip.hidden = true; document.body.appendChild(tip);
function hookHover(id) {
  const cv = $(id);
  const move = e => {
    const cfg = charts[id]; if (!cfg || !cfg.x.length || !cfg.box) return;
    const r = cv.getBoundingClientRect(), mx = (e.touches ? e.touches[0].clientX : e.clientX) - r.left;
    let best = 0, bd = Infinity;
    for (let i = 0; i < cfg.x.length; i++) { const d = Math.abs(cfg.X(i) - mx); if (d < bd) { bd = d; best = i; } }
    if (mx < cfg.box.L - 4 || mx > cfg.box.L + cfg.box.pw + 4) { leave(); return; }
    cfg.hover = best; drawChart(id, cfg);
    const title = cfg.type === 'bar' ? cfg.tipLabels?.[best] ?? cfg.labels[best] : new Date(cfg.x[best]).toLocaleString(LOC, {weekday: 'short', day: 'numeric', month: 'short', hour: '2-digit', minute: '2-digit'});
    tip.innerHTML = `<b>${esc(title)}</b>` + cfg.series.filter(s => !s.hidden).map(s => `<div><i style="background:var(${s.color})"></i>${esc(T(s.name))}: ${NL(s.data[best], s.dec ?? 1)} ${esc(s.unit || '')}</div>`).join('') + (cfg.tipExtra ? cfg.tipExtra(best) : '');
    tip.hidden = false;
    const cx = (e.touches ? e.touches[0].clientX : e.clientX), cy = (e.touches ? e.touches[0].clientY : e.clientY);
    const tw = tip.offsetWidth;
    tip.style.left = Math.min(window.innerWidth - tw - 8, cx + 14) + 'px'; tip.style.top = (cy + 14) + 'px';
  };
  const leave = () => { const cfg = charts[id]; tip.hidden = true; if (cfg && cfg.hover != null) { cfg.hover = null; drawChart(id, cfg); } };
  cv.addEventListener('mousemove', move); cv.addEventListener('mouseleave', leave);
  cv.addEventListener('touchstart', move, {passive: true}); cv.addEventListener('touchmove', move, {passive: true}); cv.addEventListener('touchend', leave);
}

/* ================================================================ 5-minuutwaarden: overzicht (24 uur) en detail */
// byte 23: vroeger blokstook; sinds 1.15.1 altijd 0x0F en niet meer gebruikt
let rangeH = 24;
async function loadRecent() {
  try {
    const buf = await api('/api/v1/history/recent');
    const dv = new DataView(buf), out = [];
    const t10 = o => { const v = dv.getInt16(o, true); return v === -32768 ? null : v / 10; };
    for (let o = 0; o + 24 <= buf.byteLength; o += 24) {
      const fl = dv.getUint16(o + 14, true), pth = dv.getInt16(o + 16, true), pel = dv.getInt16(o + 18, true);
      out.push({t: dv.getUint32(o, true), sup: t10(o + 4), ret: t10(o + 6), dhw: t10(o + 8), out: t10(o + 10), tgt: t10(o + 12),
        flow: fl === 0xFFFF ? null : fl / 10, pth: pth === -32768 ? null : pth / 1000, pel: pel < 0 ? null : pel / 1000,
        fase: dv.getUint8(o + 20), stap: dv.getUint8(o + 21), defr: dv.getUint8(o + 22)});   // byte 23: vervallen blokstook (altijd 0x0F)
    }
    recent = out;
    drawRecent();
  } catch (e) { console.warn(e); }
}
// geschatte COP uit een 5-minuutwaarde (1.18.3): zelfde formule als de firmware, maar met de buitentemperatuur
const copEstFactor = () => (S && S.d && S.d.cop_est_factor) || (cfgCache && cfgCache.cop_est_factor) || 0.45;
function copEstOf(p) {
  if (p.stap !== 3 || p.defr || p.sup == null || p.out == null) return null;
  const tc = p.sup + 3 + 273.15, lift = tc - (p.out - 6 + 273.15);
  return lift >= 10 ? Math.min(7, Math.max(1, copEstFactor() * tc / lift)) : null;
}
const hid = (id, key, def) => { const s = charts[id]?.series.find(x => x.key === key); return s ? s.hidden : def; };
function lineCfg(pts, from, now, id, full) {
  if (full) $('detBand').textContent = T('Groene achtergrond = tapwater. Debiet (rechteras): ±13–14 L/min = zones dicht (bypass), 15–17 L/min = zones open, ±22 L/min = tapwater.');
  return {type: 'line', x: pts.map(p => p.t * 1000), xMin: from * 1000, xMax: now * 1000, yUnit: '°C', y2Unit: full ? 'L/min' : undefined, maxGap: 9e5,
    bands: [{on: pts.map(p => p.fase === 6 || p.fase === 7), color: '--accent-soft'}],
    series: [
      {key: 'sup', name: 'Aanvoer', color: '--sup', data: pts.map(p => p.sup), unit: '°C', hidden: hid(id, 'sup', false)},
      {key: 'ret', name: 'Retour', color: '--ret', data: pts.map(p => p.ret), unit: '°C', hidden: hid(id, 'ret', false)},
      ...(full ? [{key: 'tgt', name: 'Aanvoerdoel', color: '--tgt', data: pts.map(p => p.tgt), unit: '°C', dash: [5, 4], width: 1.4, hidden: hid(id, 'tgt', false)}] : []),
      {key: 'dhw', name: 'Tapwater', color: '--dhw', data: pts.map(p => p.dhw), unit: '°C', hidden: hid(id, 'dhw', false)},
      {key: 'out', name: 'Buiten', color: '--out', data: pts.map(p => p.out), unit: '°C', hidden: hid(id, 'out', false)},
      ...(full ? [{key: 'flow', name: 'Debiet', color: '--flow', data: pts.map(p => p.flow), unit: 'L/min', axis: 'r', width: 1.2, hidden: hid(id, 'flow', false)}] : [])]};
}
function drawRecent() {
  const now = recent.length ? recent[recent.length - 1].t : Date.now() / 1000;
  if (view === 'overzicht') {
    const from = now - 24 * 3600;
    drawChart('cTemp', lineCfg(recent.filter(p => p.t >= from), from, now, 'cTemp', false));
    legend('lgTemp', 'cTemp', 'line');
  }
  if (view === 'trends') {
    const from = now - rangeH * 3600, pts = recent.filter(p => p.t >= from);
    drawChart('cDet', lineCfg(pts, from, now, 'cDet', true));
    legend('lgDet', 'cDet', 'line');
    const ce = pts.map(copEstOf);
    drawChart('cPow', {type: 'line', x: pts.map(p => p.t * 1000), xMin: from * 1000, xMax: now * 1000, yUnit: 'kW', y2Unit: 'COP', zero: true, maxGap: 9e5,
      series: [
        {key: 'pth', name: 'Warmte', color: '--pow', data: pts.map(p => p.pth), unit: 'kW', dec: 2, fill: true, hidden: hid('cPow', 'pth', false)},
        ...(render.copOn !== false ? [{key: 'pel', name: 'Elektrisch', color: '--el', data: pts.map(p => p.pel), unit: 'kW', dec: 2, hidden: hid('cPow', 'pel', false)}] : []),
        {key: 'cope', name: 'COP geschat', color: '--cop', data: ce, unit: '', dec: 1, axis: 'r', dash: [4, 3], width: 1.3, hidden: hid('cPow', 'cope', false)}],
      tipExtra: i => { const p = pts[i]; return render.copOn !== false && p && p.pth > 0 && p.pel > 0.15 ? `<div>COP gemeten: ${NL(p.pth / p.pel, 2)}</div>` : ''; }});
    $('powHint').textContent = T('COP geschat (rechteras) = {0} × Carnot met aanvoer + 3 K en buitentemperatuur − 6 K, alleen als de compressor draait en niet ontdooit. Berekend uit de opgeslagen 5-minuutwaarden: met de buitentemperatuur, niet de luchtvoeler van de buitenunit zoals op het overzicht.', NL(copEstFactor(), 2));
    legend('lgPow', 'cPow', 'line');
    $('recentHint').textContent = recent.length ? T('{0} van de 14 dagen gevuld. Lichte band = tapwaterbedrijf.', NL(recent.length * 5 / 1440, 1)) : T('Nog geen 5-minuutwaarden: de eerste verschijnt binnen 5 minuten nadat de tijd bekend is.');
    drawCurve();
    drawWtDet();
  }
}
// overzicht: warmte en verbruik van de laatste 30 dagen, vandaag als laatste staaf
function drawUse() {
  if (view !== 'overzicht') return;
  const map = new Map(days.map(d => [d.ymd, d]));
  const end = new Date(); end.setHours(0, 0, 0, 0);
  const rows = [];
  for (let i = 29; i >= 0; i--) {
    const dt = new Date(end); dt.setDate(end.getDate() - i);
    const ymd = dt.getFullYear() * 10000 + (dt.getMonth() + 1) * 100 + dt.getDate();
    let d = map.get(ymd);
    if (i === 0 && S && S.today) d = {cv: S.today.heat_cv, sww: S.today.heat_sww, el: S.today.elec > 0 ? S.today.elec : null, today: true};
    rows.push({label: `${dt.getDate()} ${MONTHS[dt.getMonth()]}`, tip: dt.toLocaleDateString(LOC, {weekday: 'long', day: 'numeric', month: 'long'}) + (i === 0 ? T(' (tot nu)') : ''), d});
  }
  const hasEl = render.copOn !== false && rows.some(r => r.d && r.d.el > 0);
  drawChart('cUse', {type: 'bar', x: rows.map((_, i) => i), labels: rows.map(r => r.label), tipLabels: rows.map(r => r.tip), yUnit: 'kWh',
    series: [
      {key: 'cv', name: 'Warmte CV', color: '--sup', data: rows.map(r => r.d ? r.d.cv : null), stack: 'w', unit: 'kWh', hidden: hid('cUse', 'cv', false)},
      {key: 'sww', name: 'Warmte tapwater', color: '--dhw', data: rows.map(r => r.d ? r.d.sww : null), stack: 'w', unit: 'kWh', hidden: hid('cUse', 'sww', false)},
      ...(hasEl ? [{key: 'el', name: 'Elektrisch', color: '--el', data: rows.map(r => r.d ? r.d.el : null), stack: 'e', unit: 'kWh', hidden: hid('cUse', 'el', false)}] : [])]});
  legend('lgUse', 'cUse', 'bar');
  const tot = rows.reduce((a, r) => a + (r.d ? (r.d.cv || 0) + (r.d.sww || 0) : 0), 0), el = rows.reduce((a, r) => a + (r.d && r.d.el ? r.d.el : 0), 0);
  $('useHint').textContent = days.length ? T('30 dagen: {0} kWh warmte', NL(tot, 0)) + (el > 0 && render.copOn !== false ? T(', {0} kWh elektrisch, COP {1}', NL(el, 0), NL(tot / el, 2)) : '') + '.' : T('Na de eerste nacht verschijnt hier de eerste dag.');
}

/* ================================================================ stooklijn */
function drawCurve() {
  // alleen verwarmen (fase 3), compressor aan, niet ontdooien, geldige waarden
  const pts = recent.filter(p => p.fase === 3 && p.stap === 3 && !p.defr && p.sup != null && p.out != null);
  const tgt = recent.filter(p => p.fase === 3 && p.tgt != null && p.out != null);
  const fit = (arr, k) => {
    const n = arr.length; if (n < 20) return null;
    let sx = 0, sy = 0, sxx = 0, sxy = 0;
    arr.forEach(p => { sx += p.out; sy += p[k]; sxx += p.out * p.out; sxy += p.out * p[k]; });
    const den = n * sxx - sx * sx; if (Math.abs(den) < 1e-6) return null;
    const b = (n * sxy - sx * sy) / den, a = (sy - b * sx) / n;
    return {a, b};
  };
  const fs = fit(pts, 'sup'), ft = fit(tgt, 'tgt');
  const xs = pts.map(p => p.out).concat(tgt.map(p => p.out));
  const xmin = xs.length ? Math.min(...xs) : -5, xmax = xs.length ? Math.max(...xs) : 15;
  const lineOf = f => f ? [{x: xmin, y: f.a + f.b * xmin}, {x: xmax, y: f.a + f.b * xmax}] : [];
  drawScatter('cCurve', {xUnit: T('°C buiten'), yUnit: T('°C aanvoer'), series: [
    {key: 'p', name: 'Gemeten aanvoer', color: '--sup', points: pts.map(p => ({x: p.out, y: p.sup})), dot: 2.2, alpha: 0.35, hidden: hid('cCurve', 'p', false)},
    {key: 't', name: 'Aanvoerdoel Loria', color: '--tgt', points: tgt.map(p => ({x: p.out, y: p.tgt})), dot: 1.6, alpha: 0.35, hidden: hid('cCurve', 't', false)},
    {key: 'fs', name: 'Lijn door metingen', color: '--sup', points: lineOf(fs), line: true, hidden: hid('cCurve', 'fs', false)},
    {key: 'ft', name: 'Lijn door aanvoerdoel', color: '--tgt', points: lineOf(ft), line: true, dash: [6, 4], hidden: hid('cCurve', 'ft', false)}]});
  legend('lgCurve', 'cCurve', 'line');
  if (!fs) { $('curveRes').innerHTML = `<p class="hint">${T('Nog te weinig metingen tijdens verwarmen (minimaal 20 punten van 5 minuten nodig).')}</p>`; return; }
  const at = (f, t) => NL(f.a + f.b * t, 1) + ' °C';
  $('curveRes').innerHTML = `<dl class="kv">
    <dt>${T('Metingen')}</dt><dd>${T('{0} × 5 min verwarmen, buiten {1} tot {2} °C', pts.length, NL(xmin, 1), NL(xmax, 1))}</dd>
    <dt>${T('Gemeten lijn')}</dt><dd>${T('aanvoer stijgt {0} K per graad kouder · bij 0 °C {1} · bij −10 °C {2} · bij 15 °C {3}', NL(-fs.b, 2), at(fs, 0), at(fs, -10), at(fs, 15))}</dd>
    ${ft ? `<dt>${T('Doel van de Loria')}</dt><dd>${T('{0} K per graad · bij 0 °C {1} · bij −10 °C {2}', NL(-ft.b, 2), at(ft, 0), at(ft, -10))}</dd>` : ''}
    ${S && S.v.gewenste_kamer != null ? `<dt>${T('Gewenste kamer')}</dt><dd>${NL(S.v.gewenste_kamer, 1)} °C</dd>` : ''}
  </dl><p class="hint">${T('Steiler (meer K per graad) = warmer stoken als het kouder wordt; dat stel je in met helling (par. 30). Een lijn die overal te hoog of te laag ligt, schuif je met de verschuiving (par. 31). Met 14 dagen gegevens zie je alleen het temperatuurbereik van die dagen.')}</p>`;
}
function drawScatter(id, cfg) {
  const cv = $(id); charts[id] = cfg; cfg.scatter = true;
  const dpr = window.devicePixelRatio || 1, W = cv.clientWidth, H = cvHeight(cv);
  cv.style.height = H + 'px'; cv.width = Math.round(W * dpr); cv.height = Math.round(H * dpr);
  const g = cv.getContext('2d'); g.setTransform(dpr, 0, 0, dpr, 0, 0); g.clearRect(0, 0, W, H);
  const ink = css('--muted'), grid = css('--line'); g.font = '11px ' + css('--sans');
  const all = cfg.series.filter(s => !s.hidden).flatMap(s => s.points);
  const L = 46, R = 12, Tp = 20, B = 30, pw = W - L - R, ph = H - Tp - B;
  if (!all.length) { g.fillStyle = ink; g.textAlign = 'center'; g.fillText(T('Nog geen gegevens'), W / 2, H / 2); return; }
  const tx = niceTicks(Math.min(...all.map(p => p.x)), Math.max(...all.map(p => p.x)), 6), ty = niceTicks(Math.min(...all.map(p => p.y)), Math.max(...all.map(p => p.y)), 5);
  const X = v => L + (v - tx.lo) / (tx.hi - tx.lo) * pw, Y = v => Tp + ph - (v - ty.lo) / (ty.hi - ty.lo) * ph;
  g.strokeStyle = grid; g.fillStyle = ink; g.lineWidth = 1;
  g.textAlign = 'right'; g.textBaseline = 'middle';
  ty.ticks.forEach(t => { const y = Math.round(Y(t)) + .5; g.beginPath(); g.moveTo(L, y); g.lineTo(L + pw, y); g.stroke(); g.fillText(NL(t, 0), L - 6, y); });
  g.textAlign = 'center'; g.textBaseline = 'top';
  tx.ticks.forEach(t => { const x = Math.round(X(t)) + .5; g.beginPath(); g.moveTo(x, Tp); g.lineTo(x, Tp + ph); g.stroke(); g.fillText(NL(t, 0), x, Tp + ph + 6); });
  g.textAlign = 'left'; g.fillText(T(cfg.yUnit), 2, 2); g.textAlign = 'right'; g.fillText(T(cfg.xUnit), L + pw, Tp + ph + 18);
  cfg.series.filter(s => !s.hidden).forEach(s => {
    const col = css(s.color);
    if (s.line) { if (s.points.length < 2) return; g.strokeStyle = col; g.lineWidth = 2; g.setLineDash(s.dash || []); g.beginPath(); g.moveTo(X(s.points[0].x), Y(s.points[0].y)); s.points.slice(1).forEach(p => g.lineTo(X(p.x), Y(p.y))); g.stroke(); g.setLineDash([]); return; }
    g.fillStyle = col; g.globalAlpha = s.alpha ?? 1;
    s.points.forEach(p => { g.beginPath(); g.arc(X(p.x), Y(p.y), s.dot || 2, 0, 6.2832); g.fill(); });
    g.globalAlpha = 1;
  });
}

/* ================================================================ trends: dagtotalen */
let tPeriod = '30', tMetric = 'heat', tYear = null;
async function loadDays() {
  try {
    const buf = await api('/api/v1/history/days'), dv = new DataView(buf), out = [];
    const f = o => { const v = dv.getFloat32(o, true); return isFinite(v) ? v : null; };
    for (let o = 0; o + 48 <= buf.byteLength; o += 48) {
      const ymd = dv.getUint32(o, true);
      out.push({ymd, y: Math.floor(ymd / 10000), m: Math.floor(ymd / 100) % 100, d: ymd % 100,
        cv: f(o + 4), sww: f(o + 8), el: f(o + 12), tavg: f(o + 16), tmin: f(o + 20), tmax: f(o + 24), sup: f(o + 28), dhw: f(o + 32),
        starts: dv.getUint16(o + 36, true), comp: dv.getUint16(o + 38, true) / 60, swwh: dv.getUint16(o + 40, true) / 60, inc: dv.getUint16(o + 44, true) & 1, est: (dv.getUint16(o + 44, true) >> 1) & 1, defr: dv.getUint8(o + 46), defrMin: dv.getUint8(o + 47)});
    }
    days = out;
    const years = [...new Set(days.map(d => d.y))].sort();
    $('tYear').innerHTML = years.map(y => `<option>${y}</option>`).join('');
    if (!tYear || !years.includes(tYear)) tYear = years[years.length - 1];
    $('tYear').value = tYear;
    if (view === 'trends') drawTrends();
    drawUse();
  } catch (e) { console.warn(e); banner(T('Dagtotalen laden mislukt: ') + e.message, true); }
}
function agg(list) {
  const s = k => list.reduce((a, d) => a + (d[k] ?? 0), 0);
  const avg = k => { const v = list.filter(d => d[k] != null); return v.length ? v.reduce((a, d) => a + d[k], 0) / v.length : null; };
  const cv = s('cv'), sww = s('sww'), el = s('el');
  const elDays = list.filter(d => d.el > 0.2), elHeat = elDays.reduce((a, d) => a + d.cv + d.sww, 0), elSum = elDays.reduce((a, d) => a + d.el, 0);
  return {n: list.length, cv, sww, heat: cv + sww, el: elSum > 0 ? el : null, cop: elSum > 0.5 ? elHeat / elSum : null, est: elDays.some(d => d.est),
    tavg: avg('tavg'), tmin: list.length ? Math.min(...list.map(d => d.tmin ?? 99)) : null, tmax: list.length ? Math.max(...list.map(d => d.tmax ?? -99)) : null,
    starts: s('starts'), comp: s('comp'), swwh: s('swwh'), defr: s('defr'), defrMin: s('defrMin'), inc: list.some(d => d.inc)};
}
function ymdDate(ymd) { return new Date(Math.floor(ymd / 10000), Math.floor(ymd / 100) % 100 - 1, ymd % 100); }
function drawTrends() {
  const empty = !days.length;
  $('trendEmpty').hidden = !empty; $('cTrend').hidden = empty; $('lgTrend').hidden = empty;
  $('tYear').hidden = tPeriod !== 'm';
  let rows = [];   // {label, tip, a}
  if (tPeriod === '30' || tPeriod === '90') {
    const n = +tPeriod, map = new Map(days.map(d => [d.ymd, d]));
    const end = days.length ? ymdDate(days[days.length - 1].ymd) : new Date();
    for (let i = n - 1; i >= 0; i--) {
      const dt = new Date(end); dt.setDate(end.getDate() - i);
      const ymd = dt.getFullYear() * 10000 + (dt.getMonth() + 1) * 100 + dt.getDate(), d = map.get(ymd);
      rows.push({label: `${dt.getDate()} ${MONTHS[dt.getMonth()]}`, tip: dt.toLocaleDateString(LOC, {weekday: 'long', day: 'numeric', month: 'long', year: 'numeric'}), a: d ? agg([d]) : null});
    }
  } else if (tPeriod === 'm') {
    for (let m = 1; m <= 12; m++) { const l = days.filter(d => d.y === +tYear && d.m === m); rows.push({label: MONTHS[m - 1], tip: T('{0} {1} ({2} dagen)', MONTHS[m - 1], tYear, l.length), a: l.length ? agg(l) : null}); }
  } else {
    const ys = [...new Set(days.map(d => d.y))].sort();
    ys.forEach(y => { const l = days.filter(d => d.y === y); rows.push({label: String(y), tip: T('{0} ({1} dagen)', y, l.length), a: agg(l)}); });
  }
  const A = k => rows.map(r => r.a ? r.a[k] : null);
  const per = T(tPeriod === '30' || tPeriod === '90' ? 'dag' : tPeriod === 'm' ? 'maand' : 'jaar');
  const M = {
    heat: {title: T('Warmte per {0}', per), unit: 'kWh', series: [
      {name: 'CV', color: '--sup', data: A('cv'), stack: 'w', unit: 'kWh'}, {name: 'Tapwater', color: '--dhw', data: A('sww'), stack: 'w', unit: 'kWh'},
      {name: 'Buiten gem.', color: '--out', data: A('tavg'), line: true, axis: 'r', unit: '°C', dots: true}], y2: '°C'},
    elec: {title: T('Elektrisch verbruik per {0}', per), unit: 'kWh', series: [{name: 'Elektrisch', color: '--el', data: A('el'), unit: 'kWh', dec: 1},
      {name: 'Buiten gem.', color: '--out', data: A('tavg'), line: true, axis: 'r', unit: '°C', dots: true}], y2: '°C'},
    cop: {title: T('COP per {0}', per), unit: 'COP', series: [{name: 'COP', color: '--cop', data: A('cop'), unit: '', dec: 2},
      {name: 'Buiten gem.', color: '--out', data: A('tavg'), line: true, axis: 'r', unit: '°C', dots: true}], y2: '°C'},
    tout: {title: T('Buitentemperatuur per {0}', per), unit: '°C', type: 'line', series: [
      {name: 'Max', color: '--sup', data: A('tmax'), line: true, unit: '°C', dots: true, width: 1.2},
      {name: 'Gemiddeld', color: '--out', data: A('tavg'), line: true, unit: '°C', dots: true},
      {name: 'Min', color: '--ret', data: A('tmin'), line: true, unit: '°C', dots: true, width: 1.2}]},
    starts: {title: T('Compressorstarts per {0}', per), unit: 'starts', series: [{name: 'Starts', color: '--tgt', data: A('starts'), unit: '', dec: 0}]},
    hours: {title: T('Draaiuren per {0}', per), unit: 'uur', series: [{name: 'Compressor totaal', color: '--pow', data: A('comp'), unit: 'uur'},
      {name: 'waarvan tapwater', color: '--dhw', data: A('swwh'), unit: 'uur', line: true, dots: true}]},
    defrost: {title: T('Ontdooicycli per {0}', per), unit: 'keer', series: [{name: 'Ontdooicycli', color: '--ret', data: A('defr'), unit: '', dec: 0},
      {name: 'Buiten min.', color: '--out', data: A('tmin'), line: true, axis: 'r', unit: '°C', dots: true}], y2: '°C'}
  }[tMetric];
  $('trendTitle').textContent = M.title;
  if (!empty) {
    drawChart('cTrend', {type: 'bar', x: rows.map((_, i) => i), labels: rows.map(r => r.label), tipLabels: rows.map(r => r.tip), yUnit: M.unit, y2Unit: M.y2,
      series: M.series.map(s => ({...s, hidden: charts.cTrend?.series.find(o => o.name === s.name && charts.cTrend.metric === tMetric)?.hidden})),
      metric: tMetric});
    legend('lgTrend', 'cTrend', 'bar');
  }
  drawYears();
  // tabel
  const has = rows.filter(r => r.a);
  const tot = has.length ? agg(days.filter(d => {
    if (tPeriod === 'm') return d.y === +tYear;
    if (tPeriod === 'y') return true;
    const first = rows[0] && has.length ? ymdDate(days[days.length - 1].ymd) : null;
    if (!first) return false; const lim = new Date(first); lim.setDate(lim.getDate() - (+tPeriod - 1));
    return ymdDate(d.ymd) >= lim;
  })) : null;
  $('tblTitle').textContent = T('Overzicht per {0}', per);
  const ce = render.copOn !== false || days.some(d => d.est);   // 1.18.6: ook met alleen geschatte dagen
  const head = `<thead><tr><th>${per[0].toUpperCase() + per.slice(1)}</th><th class="num">${T('CV kWh')}</th><th class="num">${T('Tapw. kWh')}</th><th class="num">${T('Warmte kWh')}</th>` +
    (ce ? `<th class="num">${T('Elektr. kWh')}</th><th class="num">COP</th>` : '') + `<th class="num">${T('Buiten °C')}</th><th class="num">Starts</th><th class="num">${T('Draaiuren')}</th></tr></thead>`;
  const tr = (lbl, a, cls = '') => `<tr class="${cls}"><td>${esc(lbl)}</td><td class="num">${NL(a.cv, 1)}</td><td class="num">${NL(a.sww, 1)}</td><td class="num">${NL(a.heat, 1)}</td>` +
    (ce ? `<td class="num">${a.est && a.el != null ? '≈ ' : ''}${NL(a.el, 1)}</td><td class="num">${a.est && a.cop != null ? '≈ ' : ''}${NL(a.cop, 2)}</td>` : '') + `<td class="num">${NL(a.tavg, 1)}</td><td class="num">${NL(a.starts, 0)}</td><td class="num">${NL(a.comp, 1)}</td></tr>`;
  const body = has.slice().reverse().map(r => tr(r.tip, r.a, r.a.inc ? 'inc' : '')).join('');
  $('trendTable').innerHTML = head + `<tbody>${body || `<tr><td colspan="${ce ? 9 : 7}">${T('Nog geen gegevens')}</td></tr>`}</tbody>` + (tot ? `<tfoot>${tr(T('Totaal'), tot)}</tfoot>` : '');
  $('tblHint').textContent = ce && days.some(d => d.est) ? T('≈ = geschat: warmte ÷ geschatte COP zolang de compressor draait (ontdooien met het laatste vermogen), plus het element volgens de teller van de Loria. Zonder standby en pomp bij stilstand; onzekerheid grofweg ± 15 %. Zonder ≈ = gemeten met de stroommeting via MQTT (minstens 90 % van de draaiminuten).') : '';
}
function drawYears() {
  const ys = [...new Set(days.map(d => d.y))].sort().slice(-4);
  const cols = ['--el', '--out', '--ret', '--sup'];
  drawChart('cYears', {type: 'bar', x: MONTHS.map((_, i) => i), labels: MONTHS, yUnit: 'kWh',
    series: ys.map((y, k) => ({name: String(y), color: cols[cols.length - ys.length + k], unit: 'kWh', alpha: k === ys.length - 1 ? 1 : 0.75,
      data: MONTHS.map((_, m) => { const l = days.filter(d => d.y === y && d.m === m + 1); return l.length ? agg(l).heat : null; })}))});
  legend('lgYears', 'cYears', 'bar');
}

/* ================================================================ registers */
async function loadRegs() {
  try {
    const regs = await api('/api/v1/registers');
    $('regTable').innerHTML = `<thead><tr><th>${T('Grootheid')}</th><th>Code</th><th class="num">${T('Waarde')}</th><th>${T('Ruw')}</th><th class="num">${T('Leeftijd')}</th><th class="num">${T('OK / fout')}</th><th>${T('Zekerheid')}</th></tr></thead><tbody>` +
      regs.map(r => {
        const z = /^Zeker/.test(r.zeker) ? 'z' : /Voorlopig|Alleen/.test(r.zeker) ? 'v' : '';
        const val = r.v == null ? '–' : (r.key === 'klok' ? fmtClock(r.v) : NL(r.v, /°C|L\/min|kWh/.test(r.unit) ? 1 : 0) + ' ' + r.unit);
        return `<tr><td>${esc(TX(r.naam))}</td><td class="mono">41 ${r.code.match(/../g).join(' ')}</td><td class="num">${esc(val)}</td><td class="mono">${esc(r.raw)}</td>` +
          `<td class="num ${r.age > 60 ? 'stale' : ''}">${r.age < 0 ? '–' : r.age + ' s'}</td><td class="num">${r.ok} / ${r.fail}</td><td><span class="badge ${z}">${esc(TX(r.zeker))}</span></td></tr>`;
      }).join('') + '</tbody>';
    $('regHint').textContent = T('functie 0x41 · elke {0} s', cfgCache?.poll_s ?? 15);
  } catch (e) { console.warn(e); }
}
// losse leesvraag (expert: Lezen); antwoord via GET /api/v1/read
async function readOnceWait(code) {
  if (DEMO) { await new Promise(r => setTimeout(r, 300)); const two = parseInt(code.slice(0, 2), 16) >= 0x80; return {code, ok: true, n: two ? 2 : 1, raw: two ? '2D 14' : '2D'}; }
  await api('/api/v1/read', {code});
  for (let i = 0; i < 20; i++) { await new Promise(r => setTimeout(r, 150)); const m = await api('/api/v1/read'); if (m.code === code && m.type === 'read') return m; }
  return {code, ok: false, exc: 0};
}

/* ================================================================ expert: waarde schrijven (achter een code) */
let xPin = '';                      // alleen in het geheugen van deze pagina
const hx4 = v => '0x' + Number(v).toString(16).toUpperCase().padStart(4, '0');
function xLock(on) { $('xBody').hidden = on; $('xPinForm').hidden = !on; $('xLockTxt').textContent = on ? T('vergrendeld') : T('ontgrendeld'); if (on) { xPin = ''; $('xPin').value = ''; } }
$('xPinForm').addEventListener('submit', async e => {
  e.preventDefault();
  try { await api('/api/v1/expert', {action: 'check', pin: $('xPin').value}); xPin = $('xPin').value; xLock(false); xPoll(); }
  catch (err) { banner(err.message, true); }
});
$('xLockBtn').addEventListener('click', () => xLock(true));
const xAreaV = () => $('xArea').value;
// klokwoorden leesbaar maken: 7786 = UU:MM, 7779 = DD-MM, 7776 = jaar
function xClk(addr, v) {
  if (v == null) return '';
  const hi = v >> 8, lo = v & 255, p2 = n => String(n).padStart(2, '0');
  return addr === '7786' ? `${p2(hi)}:${p2(lo)}` : addr === '7779' ? `${p2(lo)}-${p2(hi)}` : addr === '7776' ? String(v) : '';
}
$('xArea').addEventListener('change', () => {
  const ar = xAreaV(), c4 = ar === 'C4';
  $('xClkHint').hidden = !c4;
  $('xAddr').placeholder = c4 ? '7786' : ar === 'C6' ? '150F' : '8247';
  $('xVal').placeholder = c4 ? T('nu of 15:43') : ar === 'C6' ? T('bijv. 21,0') : T('210 of 0x00D2');
  $('xAddr').value = c4 ? '7786' : ''; $('xVal').value = c4 ? 'nu' : '';
  $('xTestHint').textContent = '';
});
// testen minimale draaitijd: soort 0 = aanvoer ×10, 1 = kamer ×10, 2 = vraag (lage byte)
const X_TESTS = {
  '87F275': {k: 0, h: 'T1: gewenste aanvoer in het werkgeheugen. Waarde in °C (bijv. huidige + 3).'},
  '87FCD0': {k: 2, h: 'T2: vraag van het CV-kanaal. Zet op 100 vlak voordat de run normaal stopt (vraag zakt dan onder 60).'},
  'C6150F': {k: 1, h: 'T3: actief kamersetpoint. Waarde in °C, bijv. 21,0 als hij nu 20,0 is. Kijk of F275 meegaat.'},
  'C61504': {k: 0, h: 'T4: gewenste aanvoer (Info 4). Waarde in °C (huidige + 3). Kijk ook op het display.'},
  'C4356E': {k: 0, h: 'T5: actief aanvoerdoel. Waarde in °C (huidige + 3).'},
  '87F4B5': {k: 0, h: 'T6: kopie van F275. Waarde in °C (huidige + 3). Laat zien welke van de twee de bron is.'}};
document.querySelectorAll('#xTests [data-t]').forEach(b => b.addEventListener('click', () => {
  const c = b.dataset.t;
  $('xArea').value = c.slice(0, 2); $('xArea').dispatchEvent(new Event('change'));
  $('xAddr').value = c.slice(2); $('xVal').value = ''; $('xVal').placeholder = X_TESTS[c].k === 2 ? '100' : T('bijv. 29,8');
  $('xTestHint').textContent = T(X_TESTS[c].h); $('xVal').focus();
}));
// testwaarde leesbaar: temperaturen s16 ÷ 10, vraag = lage byte
function xTv(kind, v) {
  if (v == null) return '–';
  if (kind === 2) return String(v & 255);
  const s = v > 32767 ? v - 65536 : v;
  return NL(s / 10, 1) + ' °C';
}
async function xSend(action) {
  const addr = (xAreaV() !== '87' ? xAreaV() : '') + $('xAddr').value.replace(/\s/g, '');
  try { await api('/api/v1/expert', {action, pin: xPin, addr, value: $('xVal').value, force: $('xForce').checked}); xPoll(); }
  catch (err) { $('xOut').textContent = err.message; }
}
$('xRead').addEventListener('click', async () => {
  const a = $('xAddr').value.replace(/\s/g, '').toUpperCase().replace(/^0X/, '');
  if (!/^[0-9A-F]{4}$/.test(a)) { $('xOut').textContent = T('Adres: 4 hexadecimale tekens, bijv. 8247.'); return; }
  $('xOut').className = 'readres'; $('xOut').textContent = T('Bezig…');
  const ar = xAreaV();
  let m; try { m = await readOnceWait(ar + a); } catch (e) { m = {ok: false, exc: 0}; }
  if (!m.ok) { $('xOut').textContent = `41 ${ar} ${a.slice(0, 2)} ${a.slice(2)}  →  ${m.exc ? T('foutcode {0}', m.exc) : T('geen antwoord')}`; return; }
  const b = (m.raw || '').split(' ').filter(Boolean).map(h => parseInt(h, 16));
  const nx = (parseInt(a, 16) + 1).toString(16).toUpperCase().padStart(4, '0');
  const u = b.length >= 2 ? b[0] * 256 + b[1] : null;
  const ck = ar === 'C4' ? xClk(a, u) : '';
  $('xOut').textContent = `41 ${ar} ${a.slice(0, 2)} ${a.slice(2)}  →  ${m.raw}\n` + (ck ? T('klok: {0}', ck) + '\n' : '') + (u != null ? T('woord {0} = {1} ({2})\n{3} = {4}   {5} = {6}\n' + 'Alleen gelezen; er is niets geschreven.', a, u, hx4(u), nx, b[0], a, b[1]) : '');
});
$('xPrep').addEventListener('click', () => xSend('prepare'));
$('xConf').addEventListener('click', () => xSend('confirm'));
$('xCancel').addEventListener('click', () => xSend('cancel'));
$('xRestore').addEventListener('click', async () => {
  try { await api('/api/v1/expert', {action: 'restore', pin: xPin}); xPoll(); } catch (err) { $('xOut').textContent = err.message; }
});
$('xForce').addEventListener('change', () => xPoll());
async function xPoll() {
  clearTimeout(xPoll.t);
  let x; try { x = await api('/api/v1/expert'); } catch (e) { return; }
  $('xWe').textContent = x.write_enabled ? '' : T('"Schrijven naar Loria toestaan" staat uit (Overzicht → Bediening). Lezen en vergelijken kan wel; schrijven pas als die aan staat.');
  const busy = ['read_old', 'writing', 'wait_back', 'read_back'].includes(x.state);
  const mon = ['mon_wait', 'mon_read', 'rst_write', 'rst_wait', 'rst_read'].includes(x.state), test = x.kind >= 0;
  const same = x.old != null && x.old === x.new;
  $('xConf').hidden = x.state !== 'confirm'; $('xCancel').hidden = !['confirm', 'done', 'error'].includes(x.state);
  $('xConf').disabled = (same && !$('xForce').checked) || !x.write_enabled;
  $('xPrep').disabled = busy || mon;
  $('xRestore').hidden = !(test && (x.state === 'mon_wait' || (x.state === 'done' && x.old != null)));
  const line = `${x.area || '87'} ${x.addr}`;
  const c4 = x.area === 'C4' && !test, ck = v => test && v != null ? ` = ${xTv(x.kind, v)}` : c4 && v != null ? ` = ${xClk(x.addr, v)}` : '';
  let txt = '';
  if (x.state === 'read_old') txt = T('{0}: huidige waarde lezen…', line);
  else if (x.state === 'confirm') txt = T('{0}\n  nu:    {1} ({2})\n  nieuw: {3} ({4})\n{5}', line, x.old, hx4(x.old) + ck(x.old), x.new, hx4(x.new) + ck(x.new) + (x.now ? ' ' + T('(netwerktijd; wordt bij bevestigen opnieuw genomen)') : ''), TX(x.msg)) + (same ? '\n' + T('Gelijk: alleen met "toch schrijven".') : '');
  else if (busy) txt = T('{0}: schrijven en teruglezen…', line);
  else if (x.state === 'done') txt = T('{0}\n  oud:    {1} ({2})\n  nieuw:  {3} ({4})\n  echo:   {5} → {6}\n  terug:  {7}\n  resultaat: {8}', line, x.old ?? '–', x.old != null ? hx4(x.old) + ck(x.old) : '–', x.new, hx4(x.new) + ck(x.new), x.echo || T('geen'), x.echo_ok ? T('gelijk') : T('wijkt af'),
    x.back != null ? `${x.back} (${hx4(x.back)}${ck(x.back)})` : '–', x.result);
  else if (x.state === 'error') txt = TX(x.msg);
  if (test && (mon || x.state === 'done')) {
    txt = T('{0}\n  oud:    {1}\n  nieuw:  {2}\n  echo:   {3}\n  terug:  {4} → {5}', line, xTv(x.kind, x.old), xTv(x.kind, x.new), x.echo_ok ? T('gelijk') : T('wijkt af'), xTv(x.kind, x.back), x.result) +
      '\n' + TX(x.msg) + (x.restore_in != null ? '\n' + T('Automatisch terugzetten (als de waarde er nog staat) over {0} s.', x.restore_in) : '') + (x.restore ? '\n' + T('Terugzetten: {0}', TX(x.restore)) : '');
  }
  const fl = test ? (x.follow || []) : [];
  $('xFollowWrap').hidden = !fl.length;
  if (fl.length) $('xFollow').innerHTML = `<thead><tr><th class="num">${T('Na')}</th><th class="num">${T('Waarde')}</th><th>${T('Staat')}</th><th>${T('Compressor')}</th><th class="num">${T('Last')}</th><th class="num">${T('Aanvoer')}</th><th class="num">${T('Aanvoerdoel')}</th></tr></thead><tbody>` +
    fl.map(f => `<tr><td class="num">${f.t} s</td><td class="num">${xTv(x.kind, f.v)}</td><td>${f.v == null ? T('lezen mislukt') : (x.kind === 2 ? (f.v & 255) === (x.new & 255) : f.v === x.new) ? T('onze waarde') : T('overschreven')}</td><td>${f.comp ? T('aan') : T('stilstand')}</td><td class="num">${f.last != null ? NL(f.last, 0) + ' %' : '–'}</td><td class="num">${f.aanv != null ? NL(f.aanv, 1) : '–'}</td><td class="num">${f.doel != null ? NL(f.doel, 1) : '–'}</td></tr>`).join('') + '</tbody>';
  $('xOut').textContent = txt;
  $('xOut').className = 'readres' + (x.state === 'done' && !test ? (x.result === 'OK' ? ' okres' : ' badres') : '');
  if ((busy || mon) && view === 'registers') xPoll.t = setTimeout(xPoll, busy ? 300 : 1000);
  try {
    const w = await api('/api/v1/writes');
    $('xWr').textContent = T('Schrijfacties vandaag: {0}. Maximum {1} per EEPROM-pagina per dag, schrijfrem {2} min per adres (Instellingen → Loria).',
      w.pages?.length ? w.pages.map(p => T('{0}: {1}×', p.range, p.n)).join(', ') : T('geen'), w.page_max, w.rem_min);
  } catch (e) { /* oudere firmware */ }
}

/* ================================================================ bediening: bedrijfsstanden, setpoints, weekprogramma's */
const MODE_NAME = {0: 'Uit', 1: 'Afwezig', 2: 'Eco', 3: 'Comfort', 4: 'PROG'};
const DAYS = ['ma', 'di', 'wo', 'do', 'vr', 'za', 'zo'];
let CTL = null;                       // volledige status incl. weekprogramma's (GET /api/v1/ctl)
async function loadCtl() {
  try { CTL = await api('/api/v1/ctl'); renderCtl(); renderLife(); } catch (e) { console.warn(e); }
}
const qTime = q => `${String(Math.floor(q / 4)).padStart(2, '0')}:${String(q % 4 * 15).padStart(2, '0')}`;
// comfortblokken van dag d (0 = maandag) uit 42 programmabytes
function dayBlocks(arr, d) {
  const out = [];
  if (!arr || arr.length < 42) return out;
  for (let f = 0; f < 3; f++) { const s = arr[d * 6 + f * 2], e = arr[d * 6 + f * 2 + 1]; if (s <= 96 && e <= 96 && e > s) out.push([s, e]); }
  return out;
}
function barHtml(blocks, nowMin) {
  return blocks.map(([s, e]) => `<i style="left:${s / 96 * 100}%;width:${(e - s) / 96 * 100}%" title="${qTime(s)}–${qTime(e)}"></i>`).join('') +
    (nowMin != null ? `<span class="now" style="left:${nowMin / 1440 * 100}%"></span>` : '');
}
function weekHtml(arr, p) {
  if (!arr || arr.length < 42) return `<p class="hint">${T(CTL?.prog?.busy ? 'Bezig met lezen…' : 'Nog niet gelezen.')}</p>`;
  let h = '';
  for (let d = 0; d < 7; d++) {
    const today = p.dow === d, bl = dayBlocks(arr, d);
    h += `<span class="d${today ? ' today' : ''}">${T(DAYS[d])}</span><div class="bar">${barHtml(bl, today ? p.min : null)}</div>`;
    h += `<span></span><span class="txt">${bl.length ? bl.map(([s, e]) => `${qTime(s)}–${qTime(e)}`).join(' · ') : T('geen comfortblok')}</span>`;
  }
  return h + `<span></span><div class="ax"><span>0</span><span>6</span><span>12</span><span>18</span><span>24</span></div>`;
}
function renderCtl() {
  const c = S?.ctl, v = S?.v || {};
  if (!c) return;
  const mn = m => m == null ? '–' : T(MODE_NAME[m] ?? '?');
  // overzicht: programmabalk
  $('psCvMode').textContent = mn(c.cv.mode); $('psSwwMode').textContent = mn(c.sww.mode);
  const strip = t => TX((t || '').replace(/^PROG · /, '').replace(/^(Comfort|Eco) \(vast\) · /, ''));
  $('psCvTxt').textContent = strip(c.cv.txt); $('psSwwTxt').textContent = strip(c.sww.txt);
  const p = CTL?.prog || {};
  $('dbCv').innerHTML = p.dow != null ? barHtml(c.cv.mode === 4 ? dayBlocks(p.cv, p.dow) : c.cv.mode === 3 ? [[0, 96]] : [], p.min) : '';
  $('dbSww').innerHTML = p.dow != null ? barHtml(c.sww.mode === 4 ? dayBlocks(p.sww, p.dow) : c.sww.mode === 3 ? [[0, 96]] : [], p.min) : '';
  if (view !== 'bediening' && view !== 'instellingen') return;   // 1.18.7: installateursinstellingen staan onder Instellingen
  // bediening
  $('bCvTxt').textContent = TX(c.cv.txt || ''); $('bSwwTxt').textContent = TX(c.sww.txt || '');
  const busy = !['idle', 'done', 'error'].includes(c.job.state);
  document.querySelectorAll('.modeseg').forEach(sg => {
    const m = sg.dataset.key === 'modus_cv' ? c.cv.mode : c.sww.mode;
    sg.classList.toggle('busy', busy);
    sg.querySelectorAll('button').forEach(b => { if (!b.classList.contains('arm')) b.setAttribute('aria-pressed', String(m != null && +b.dataset.v === m)); });
  });
  const setIn = (form, x) => { const i = form.querySelector('input'); if (document.activeElement !== i && x != null && !i.dataset.touched) i.value = x; };
  document.querySelectorAll('.valform').forEach(f => setIn(f, v[f.dataset.key]));
  $('curRoomEco').textContent = v.kamer_eco == null ? '–' : NL(v.kamer_eco, 1) + ' °C';
  $('curSwwC').textContent = v.sww_comfort == null ? '–' : NL(v.sww_comfort, 0) + ' °C';
  $('curSwwE').textContent = v.sww_eco == null ? '–' : NL(v.sww_eco, 0) + ' °C';
  const ro = [['Helling (30)', v.stooklijn_helling, 1, ''], ['Verschuiving (31)', v.stooklijn_verschuiving, 1, ' K'], ['Max. aanvoer (32)', v.max_aanvoer, 0, ' °C'],
    ['Invloed ruimtevoeler (33)', v.ruimtevoeler, 0, ' %'], ['Pompstand (70)', v.pompstand, 0, ''], ['Gewenste aanvoer nu', v.gewenste_aanvoer, 1, ' °C']];
  $('bCvRo').innerHTML = ro.map(([k, x, dd, u]) => `<dt>${esc(T(k))}</dt><dd>${x == null ? '–' : NL(x, dd) + u}</dd>`).join('') +
    (v.pompsnelheid != null ? `<dt>${esc(T('Pompsnelheid nu'))}</dt><dd>${NL(v.pompsnelheid, 0)} %</dd>` : '');
  // installateursinstellingen (1.18)
  document.querySelectorAll('.instseg').forEach(sg => {
    const x = v[sg.dataset.key];
    sg.classList.toggle('busy', busy);
    sg.querySelectorAll('button').forEach(b => { if (!b.classList.contains('arm')) b.setAttribute('aria-pressed', String(x != null && +b.dataset.v === x)); });
  });
  document.querySelectorAll('.instform').forEach(f => setIn(f, v[f.dataset.key]));
  $('curHelling').textContent = v.stooklijn_helling == null ? '–' : NL(v.stooklijn_helling, 1);
  $('curVersch').textContent = v.stooklijn_verschuiving == null ? '–' : NL(v.stooklijn_verschuiving, 1) + ' K';
  $('curMaxAanv').textContent = v.max_aanvoer == null ? '–' : NL(v.max_aanvoer, 0) + ' °C';
  $('curP72').textContent = v.par72 == null ? '–' : NL(v.par72, 0) + ' °C';
  $('instWriteOff').hidden = !S || !!S.write;
  const lg = c.leg || {};
  $('legAuto').checked = lg.auto !== false;
  $('legState').textContent = lg.state === 'vrijgegeven' ? T('Nu: par. 8 tijdelijk vrijgegeven door Loribus.') : lg.state === 'klaar' ? T('Vandaag klaar.') : '';
  if (lg.err) $('legState').textContent += ' ' + T('Fout: {0}', lg.err);
  const legBlock = v.par73 === 1 && v.par8 === 1 && lg.auto === false;
  $('instState').textContent = legBlock ? T('Let op: antilegionella (par. 73) staat aan, maar par. 8 verbiedt het element voor tapwater. De cyclus van vrijdag 03:00 mislukt dan; na 3 keer volgt fout 148.') :
    ['par7', 'par8', 'par71', 'par73'].some(k => v[k] == null) ? T('Nog niet alle parameters gelezen (elke 10 min, of druk op Opnieuw lezen).') : '';
  $('instState').classList.toggle('warnTxt', legBlock);
  const h = c.heat_now;
  $('heatNow').hidden = h.active; $('heatStop').hidden = !h.active;
  $('heatTxt').textContent = h.active ? T(['', 'Comfort aangezet; wacht tot de lading begint (max. 20 min).', 'Lading loopt; daarna terug naar {0}.', 'Bezig met terugzetten naar {0}…'][h.phase] || '', T(h.prev)) :
    T('Zet de stand op comfort tot de lading klaar is en daarna terug (2 schrijfacties).');
  // laatste schrijfactie
  const o = $('ctlOut');
  if (c.job.state !== 'idle' && (busy || c.job.ago < 600)) {
    o.hidden = false;
    o.textContent = busy ? T('{0}: lezen, schrijven en teruglezen…', c.job.key) : `${c.job.result}  ${c.job.msg}`;
    o.className = 'readres' + (busy ? '' : c.job.result === 'OK' || c.job.result === 'GELIJK' ? ' okres' : ' badres');
  } else o.hidden = true;
  // weekprogramma's
  if (CTL) {
    const P = CTL.prog || {};
    $('weekCv').innerHTML = weekHtml(P.cv, P);
    $('weekSww').innerHTML = weekHtml(P.sww, P);
    $('progAt').textContent = P.at ? T('gelezen {0}', new Date(P.at * 1000).toLocaleTimeString(LOC, {hour: '2-digit', minute: '2-digit'})) : '';
    $('leadSeg').querySelectorAll('button').forEach(b => b.setAttribute('aria-pressed', String(+b.dataset.v === (P.lead ?? 0))));
    const diffTxt = (blk, diff, w) => [diff ? T('display toont andere tijden') : '', w?.has ? (w.same ? T('Loribus bewaakt ✓') : T('wijkt af van Loribus')) : '', w?.fight ? T('Loribus stopt vandaag met terugzetten') : ''].filter(Boolean).join(' · ');
    $('cvDiff').textContent = diffTxt('cv', P.cv_display_diff, P.want_cv);
    $('swwDiff').textContent = diffTxt('sww', P.sww_display_diff, P.want_sww);
    for (const [blk, id] of [['cv', 'peCv'], ['sww', 'peSww']]) { const el = $(id); if (!el.dataset.built || !el.closest('details').open) peBuild(el, blk, P[blk]); }
    const j = P.job || {}, o = $('progOut');
    if (j.state && j.state !== 'idle' && (j.state === 'write' || j.state === 'verify' || j.ago < 600)) {
      o.hidden = false;
      o.textContent = j.state === 'write' ? T('Schrijven naar het werkgeheugen: {0} van {1} woorden…', j.done, j.total) : j.state === 'verify' ? T('Teruglezen…') : j.msg;
      o.className = 'readres' + (j.state === 'done' ? ' okres' : j.state === 'error' ? ' badres' : '');
    } else o.hidden = true;
  }
  const ck = (CTL || c).clock;
  if (ck) $('clockTxt').textContent = ck.diff_min == null ? T('Klok Loria: nog niet vergeleken met de netwerktijd.') :
    Math.abs(ck.diff_min) <= 1 ? T('Klok Loria {0} · gelijk aan de netwerktijd.', ck.loria) :
    T('Klok Loria {0} · netwerktijd {1} · wijkt {2} min af. De programma\'s volgen de klok van de Loria; zet de klok op het display gelijk, of test Expert → gebied C4 met waarde "nu".', ck.loria, ck.net, (ck.diff_min > 0 ? '+' : '') + ck.diff_min);
}
async function ctlJobWait() {
  for (let i = 0; i < 25; i++) {
    await new Promise(r => setTimeout(r, 500));
    try { CTL = await api('/api/v1/ctl'); } catch (e) { break; }
    if (S) { S.ctl = {...S.ctl, ...CTL}; renderCtl(); }
    if (['done', 'error'].includes(CTL.job.state)) {
      banner(CTL.job.result === 'OK' ? T('Geschreven en teruggelezen: OK.') : CTL.job.result === 'GELIJK' ? T('Al ingesteld; niet geschreven.') : `${CTL.job.result}: ${CTL.job.msg}`, CTL.job.result !== 'OK' && CTL.job.result !== 'GELIJK');
      setTimeout(loadCtl, 2500); loadWrites();
      return;
    }
  }
}
async function loadWrites() {
  try {
    const w = await api('/api/v1/writes');
    $('ctlWr').textContent = T('Schrijfacties vandaag: {0} (max. {1} per EEPROM-pagina, rem {2} min per adres)', w.pages?.length ? w.pages.map(p => T('{0}: {1}×', p.range, p.n)).join(', ') : T('geen'), w.page_max, w.rem_min);
  } catch (e) { /* oudere firmware */ }
}
async function ctlWrite(key, value) {
  try { await api('/api/v1/ctl', {action: 'write', key, value}); ctlJobWait(); }
  catch (err) { banner(err.message, true); }
}
document.querySelectorAll('.modeseg').forEach(sg => sg.addEventListener('click', e => {
  const b = e.target.closest('button'); if (!b || b.getAttribute('aria-pressed') === 'true') return;
  const v = +b.dataset.v;
  if (v === 0 && !b.classList.contains('arm')) {   // "Uit" eerst bevestigen
    b.classList.add('arm'); b.textContent = T('Zeker uit?');
    setTimeout(() => { b.classList.remove('arm'); b.textContent = T('Uit'); }, 4000);
    return;
  }
  b.classList.remove('arm'); if (v === 0) b.textContent = T('Uit');
  ctlWrite(sg.dataset.key, v);
}));
document.querySelectorAll('.valform').forEach(f => {
  const i = f.querySelector('input');
  i.addEventListener('input', () => { i.dataset.touched = 1; });
  f.addEventListener('submit', e => { e.preventDefault(); delete i.dataset.touched; ctlWrite(f.dataset.key, parseFloat(i.value)); });
});
// installateursinstellingen: tweede klik binnen 4 s bevestigt (EEPROM)
function instArm(b, label) {
  if (b.classList.contains('arm')) { clearTimeout(b._armT); b.classList.remove('arm'); b.textContent = b._lbl; return true; }
  document.querySelectorAll('#instPanel .arm').forEach(x => { clearTimeout(x._armT); x.classList.remove('arm'); x.textContent = x._lbl; });
  b._lbl = b.textContent; b.classList.add('arm'); b.textContent = label;
  b._armT = setTimeout(() => { b.classList.remove('arm'); b.textContent = b._lbl; }, 4000);
  return false;
}
document.querySelectorAll('.instseg').forEach(sg => sg.addEventListener('click', e => {
  const b = e.target.closest('button'); if (!b || b.getAttribute('aria-pressed') === 'true') return;
  const vv = S?.v || {}, k = sg.dataset.key, x = +b.dataset.v, la = S?.ctl?.leg?.auto !== false;
  const clash = la ? null : (k === 'par73' && x === 1 && vv.par8 === 1) ? T('Bevestig: {0} (par. 8 verbiedt element)', b.textContent) :
                (k === 'par8' && x === 1 && vv.par73 === 1) ? T('Bevestig: {0} (blokkeert par. 73)', b.textContent) : null;
  if (!instArm(b, clash || T('Bevestig: {0}', b.textContent))) return;
  ctlWrite(sg.dataset.key, +b.dataset.v);
}));
$('legAuto').addEventListener('change', async e => {
  try { await api('/api/v1/config', {leg_auto: e.target.checked}); banner(e.target.checked ? T('Automaat aan: par. 8 wordt alleen rond de antilegionellacyclus vrijgegeven.') : T('Automaat uit.')); }
  catch (err) { banner(err.message, true); e.target.checked = !e.target.checked; }
});
document.querySelectorAll('.instform').forEach(f => {
  const i = f.querySelector('input'), b = f.querySelector('button');
  i.addEventListener('input', () => { i.dataset.touched = 1; });
  f.addEventListener('submit', e => {
    e.preventDefault();
    const st = parseFloat(i.step) || 0.1, dd = st >= 1 ? 0 : 1, x = Math.round(parseFloat(i.value) / st) * st;
    if (!isFinite(x)) return;
    if (x < +i.min - 1e-9 || x > +i.max + 1e-9) { banner(T('Waarde buiten het bereik {0}–{1}.', NL(+i.min, dd), NL(+i.max, dd)), true); return; }
    const low = f.dataset.key === 'max_aanvoer' && x < 38;
    if (!instArm(b, low ? T('Bevestig {0} (topt af)', NL(x, dd)) : T('Bevestig {0}', NL(x, dd)))) return;
    delete i.dataset.touched; ctlWrite(f.dataset.key, +x.toFixed(dd));
  });
});
/* ---- pauze verwarming (RAM F1E8, 1.15) */
function renderPz() {
  const p = S && S.pz; if (!p || !$('pzNow')) return;
  $('pzP36').textContent = p.par36 == null ? '' : T('par. 36 = {0} °C/h', NL(p.par36, 1));
  $('pzNow').textContent = p.active ? T('Pauze loopt nog {0} min ({1}).', Math.ceil(p.remain_s / 60), p.own ? TX(p.why) : T('door de Loria, par. 36')) :
    (p.par36 === 0 ? T('Par. 36 staat op 0: pauzes zijn niet mogelijk.') : T('Geen pauze.'));
  const parts = [];
  if (p.auto) parts.push(T('pendelrem')); if (p.price) parts.push(T('dure uren')); if (p.sun) parts.push(T('zonnestroom'));
  $('pzSlimP36').textContent = $('pzP36').textContent;
  $('pzAutoTxt').textContent = (parts.length ? T('Aan: {0}.', parts.join(', ')) : T('Uit.')) +
    (p.count_today ? ' ' + T('Vandaag {0} pauzes, automatisch {1} min.', p.count_today, p.auto_min_today) : '') +
    (p.last ? ' ' + T('Laatste: {0}.', TX(p.last)) : '') + (p.fault ? ' ' + T('Storing: de Loria nam de pauze niet over.') : '');
  $('pzSlimNow').textContent = $('pzNow').textContent + ' ' + $('pzAutoTxt').textContent;
  // lerende pendelrem: tabel per band
  const L = p.learn; $('pzLearnBox').hidden = !L;
  if (L) {
    const deg0 = x => (x > 0 ? '+' : '') + NL(x, 0);
    const when = t => t ? new Date(t * 1000).toLocaleString(LOC, {day: 'numeric', month: 'short', hour: '2-digit', minute: '2-digit'}) : '–';
    $('pzLearn').querySelector('tbody').innerHTML = L.length ? L.map(b => `<tr${b.now ? ' class="now"' : ''}><td>${esc(deg0(b.lo))} … ${esc(deg0(b.hi))} °C${b.now ? ' ◀' : ''}</td>` +
      `<td>${b.off ? `<b class="bad">${esc(T('uit (hielp niet)'))}</b>` : esc(NL(b.pause_min, 0) + ' min')}</td><td>${b.run_avg_min == null ? '–' : esc(NL(b.run_avg_min, 0) + ' min')}</td>` +
      `<td>${b.n}${b.fail ? ' · ' + esc(T('{0}× geen effect', b.fail)) : ''}</td><td>${b.adj > 0 ? '↑ ' : b.adj < 0 ? '↓ ' : b.n ? '= ' : ''}${esc(when(b.at))}</td></tr>`).join('') :
      `<tr><td colspan="5">${esc(T('Nog niets geleerd.'))}</td></tr>`;
    $('pzLearnTxt').textContent = T('Doel: runs van minimaal {0} min. Na elke pendelrem-pauze meet Loribus de volgende run: te kort → pauze langer (max. ×1,5 en +15 min per keer), ruim te lang (> 1,5 × doel) → 10 % korter. Runs met tapwater of ontdooien tellen niet mee.', p.target_min) +
      (p.measuring ? ' ' + T('Nu: de run na een pauze wordt gemeten.') : '');
  }
}
$('pzLearnReset').onclick = async () => {
  const b = $('pzLearnReset');
  if (!b.classList.contains('arm')) { b.classList.add('arm'); b.textContent = T('Zeker wissen?'); setTimeout(() => { b.classList.remove('arm'); b.textContent = T('Geleerde pauzes wissen'); }, 4000); return; }
  b.classList.remove('arm'); b.textContent = T('Geleerde pauzes wissen');
  try { await api('/api/v1/ctl', {action: 'pause_learn_reset'}); banner(T('Geleerde pauzes gewist.')); } catch (err) { banner(err.message, true); }
};
$('pzForm').addEventListener('submit', async e => {
  e.preventDefault();
  const m = parseInt($('pzMin').value, 10);
  if (!(m >= 1 && m <= 240)) { banner(T('Pauze: 1–240 minuten.'), true); return; }
  try { await api('/api/v1/ctl', {action: 'pause', value: m * 60}); banner(T('Pauze van {0} min gestart.', m)); } catch (err) { banner(err.message, true); }
});
$('pzStop').onclick = async () => { try { await api('/api/v1/ctl', {action: 'pause', value: 0}); banner(T('Pauze gestopt.')); } catch (err) { banner(err.message, true); } };
$('heatNow').onclick = async () => { try { await api('/api/v1/ctl', {action: 'heat_now'}); ctlJobWait(); } catch (err) { banner(err.message, true); } };
$('heatStop').onclick = async () => { try { await api('/api/v1/ctl', {action: 'heat_stop'}); banner(T('Nu opwarmen gestopt; de stand gaat terug.')); setTimeout(loadCtl, 1500); } catch (err) { banner(err.message, true); } };
/* ---- weekprogramma bewerken (werkgeheugen; dagen maandag eerst, 3 blokken per dag) */
const Q_OPTS = (() => { let h = '<option value="100">–</option>'; for (let q = 0; q <= 96; q++) h += `<option value="${q}">${qTime(q)}</option>`; return h; })();
function peBuild(el, blk, arr) {
  if (!arr || arr.length < 42) { el.innerHTML = `<p class="hint">${T('Programma nog niet gelezen.')}</p>`; return; }
  let h = '<div class="pegrid"><span></span>' + [1, 2, 3].map(n => `<span class="hint">${T('blok {0}', n)}</span>`).join('');
  for (let d = 0; d < 7; d++) {
    h += `<span class="d">${T(DAYS[d])}</span>`;
    for (let f = 0; f < 3; f++) {
      const sv = arr[d * 6 + f * 2], ev = arr[d * 6 + f * 2 + 1];
      h += `<span class="pr"><select data-d="${d}" data-i="${f * 2}" aria-label="${T(DAYS[d])} ${T('blok {0}', f + 1)} ${T('begin')}">${Q_OPTS}</select>–<select data-d="${d}" data-i="${f * 2 + 1}" aria-label="${T(DAYS[d])} ${T('blok {0}', f + 1)} ${T('einde')}">${Q_OPTS}</select></span>`;
    }
  }
  h += '</div><div class="btnrow"><button class="btn ghost" type="button" data-a="copy">' + T('Maandag naar alle dagen') + '</button><button class="btn ghost" type="button" data-a="wd">' + T('Maandag naar ma–vr') +
    '</button><button class="btn ghost" type="button" data-a="reset">' + T('Huidige tijden') + '</button><button class="btn" type="button" data-a="write">' + T('Schrijven') + '</button></div>' +
    `<p class="hint">${T('Per kwartier. Leeg blok = –. Blokken van voren af vullen en niet laten overlappen. Schrijven zet alleen het werkgeheugen; het display blijft de oude tijden tonen.')}</p>`;
  el.innerHTML = h;
  el.querySelectorAll('select').forEach(sel => { const v = arr[+sel.dataset.d * 6 + +sel.dataset.i]; sel.value = v > 96 ? '100' : String(v); });
  el.dataset.built = 1;
}
function peRead(el) {
  const out = new Array(42).fill(100);
  el.querySelectorAll('select').forEach(sel => { out[+sel.dataset.d * 6 + +sel.dataset.i] = +sel.value; });
  return out;
}
function peCheck(a) {
  for (let d = 0; d < 7; d++) {
    let prev = -1, empty = false;
    for (let f = 0; f < 3; f++) {
      const s = a[d * 6 + f * 2], e = a[d * 6 + f * 2 + 1];
      if (s === 100 && e === 100) { empty = true; continue; }
      if (s === 100 || e === 100) return T('{0}, blok {1}: vul begin én einde in (of beide –).', T(DAYS[d]), f + 1);
      if (empty) return T('{0}, blok {1}: vul de blokken van voren af.', T(DAYS[d]), f + 1);
      if (e <= s) return T('{0}, blok {1}: het einde moet na het begin liggen.', T(DAYS[d]), f + 1);
      if (s < prev) return T('{0}, blok {1}: overlapt met het vorige blok.', T(DAYS[d]), f + 1);
      prev = e;
    }
  }
  return '';
}
document.querySelectorAll('.progedit').forEach(det => det.addEventListener('click', async e => {
  const b = e.target.closest('button'); if (!b) return;
  const el = det.querySelector('.pe'), blk = det.dataset.blk;
  if (b.dataset.a === 'reset') { peBuild(el, blk, CTL?.prog?.[blk]); return; }
  if (b.dataset.a === 'copy' || b.dataset.a === 'wd') {
    const a = peRead(el), n = b.dataset.a === 'copy' ? 7 : 5;
    for (let d = 1; d < n; d++) for (let i = 0; i < 6; i++) a[d * 6 + i] = a[i];
    el.querySelectorAll('select').forEach(sel => { sel.value = String(a[+sel.dataset.d * 6 + +sel.dataset.i]); });
    return;
  }
  if (b.dataset.a === 'write') {
    const a = peRead(el), err = peCheck(a);
    if (err) { banner(err, true); return; }
    try {
      await api('/api/v1/ctl', {action: 'prog_write', blk, days: a.map(x => x === 100 ? 100 : x)});
      banner(T('Bezig met schrijven naar het werkgeheugen…'));
      progJobWait();
    } catch (err2) { banner(err2.message, true); }
  }
}));
async function progJobWait() {
  for (let i = 0; i < 90; i++) {
    await new Promise(r => setTimeout(r, 1000));
    try { CTL = await api('/api/v1/ctl'); } catch (e) { break; }
    renderCtl();
    const j = CTL.prog?.job || {};
    if (j.state === 'done' || j.state === 'error') {
      banner(j.msg || '', j.state === 'error');
      document.querySelectorAll('.pe').forEach(el => { delete el.dataset.built; });
      renderCtl();
      return;
    }
  }
}
$('leadSeg').addEventListener('click', async e => {
  const b = e.target.closest('button'); if (!b || b.getAttribute('aria-pressed') === 'true') return;
  try { await api('/api/v1/ctl', {action: 'prog_lead', lead: +b.dataset.v}); banner(+b.dataset.v ? T('Loribus is leidend: het huidige programma wordt bewaakt.') : T('Het display is leidend; Loribus bewaakt niet meer.')); loadCtl(); }
  catch (err) { banner(err.message, true); }
});
/* ---- compressor en ontdooien vandaag (Trends) */
function renderComp() {
  const d = S?.d; if (!d || view !== 'trends') return;
  const mn = x => x == null ? '–' : T('{0} min', NL(x, 0));
  const rows = [['Compressorstarts (teller Loria)', NL(d.starts ?? 0, 0)], ['Afgeronde draaiperiodes', NL(d.runs ?? 0, 0)],
    ['Looptijd vandaag', mn((d.run_min_today ?? 0) + (d.run_now_min ?? 0))], ['Gemiddelde periode', d.runs ? mn(d.run_avg_min) : '–'],
    ['Kortste / langste periode', d.runs ? `${mn(d.run_shortest_min)} / ${mn(d.run_longest_min)}` : '–'], ['Loopt nu', d.run_now_min ? mn(d.run_now_min) : T('nee')],
    ['Gemiddelde last tijdens draaien', d.load_avg == null ? '–' : NL(d.load_avg, 0) + ' %'],
    ['Ontdooiingen', `${NL(d.defrosts ?? 0, 0)} · ${mn(d.defrost_min)}`], ['Laatste ontdooiing', d.defrost_last_s ? T('{0} min', NL(d.defrost_last_s / 60, 1)) : '–']];
  $('compStats').innerHTML = rows.map(([k, v]) => `<dt>${esc(T(k))}</dt><dd>${v}</dd>`).join('');
  $('compSrc').textContent = d.defrost_src === 'vraag_cv' ? T('ontdooien herkend aan de vraag van het verwarmingskanaal (FCD0)') : T('ontdooien herkend aan koudemiddel en ΔT');
}
$('progRefresh').onclick = async () => { try { await api('/api/v1/ctl', {action: 'refresh'}); banner(T('Bezig met lezen; klaar binnen ongeveer 10 s.')); setTimeout(loadCtl, 4000); setTimeout(loadCtl, 12000); } catch (err) { banner(err.message, true); } };
setInterval(() => { if (view === 'bediening' || view === 'overzicht' || view === 'slim' || view === 'instellingen') loadCtl(); }, 60000);

/* ================================================================ schrijfacties en levensduur (slim stoken) */
/* ---------------------------------------------------------------- 1.18.15: foutcodes (web/storingen.json, ook de bron voor de firmware) */
let FAULTS = null;
async function loadFaults() {
  try { FAULTS = window.LORIBUS_STORINGEN || await (await fetch('storingen.json', {cache: 'no-cache'})).json(); } catch (_) { FAULTS = null; }
  renderFaults.key = null;
  renderFaults();
}
function faultInfo(code) { return FAULTS && FAULTS.module ? FAULTS.module.find(f => f.code === code) : null; }
// zelfde opbouw als de tekst van de firmware (logboek, MQTT), maar in de gekozen taal
function faultLine(code) {
  const f = faultInfo(code);
  if (!f) return T('Er{0} – onbekende code (niet in de handleiding)', code);
  const why = LANG === 'en' ? f.cause : f.oorzaak;
  return `Er${code} – ${LANG === 'en' ? f.en : f.nl} ` + (f.groot ? T('(grote fout: veiligheidsmodus)') : T('(kleine fout)')) + (why ? '. ' + why : '');
}
function renderFaults() {
  const code = S ? S.fault || 0 : 0, key = `${code}|${LANG}|${!!FAULTS}`;
  if (renderFaults.key === key) return;
  renderFaults.key = key;
  $('fcNow').textContent = code ? T('Nu op het display: Er{0}', code) : (S ? T('Geen storing op het display') : '');
  if (code && renderFaults.code !== code) $('faultPanel').open = true;   // bij een nieuwe storing de lijst openklappen
  renderFaults.code = code;
  if (!FAULTS) { $('fcMod').innerHTML = `<tbody><tr><td>${esc(T('Foutcodelijst niet geladen.'))}</td></tr></tbody>`; $('fcOut').innerHTML = ''; return; }
  const en = LANG === 'en';
  $('fcMod').innerHTML = `<thead><tr><th>${esc(T('Code'))}</th><th>${esc(T('Soort'))}</th><th>${esc(T('Omschrijving'))}</th><th>${esc(T('Mogelijke oorzaak'))}</th></tr></thead><tbody>` +
    FAULTS.module.map(f => `<tr${f.code === code ? ' class="flt"' : ''}><td class="mono">Er${f.code}</td><td>${esc(f.groot ? T('groot (stop)') : T('klein'))}</td>` +
      `<td class="wrap">${esc(en ? f.en : f.nl)}</td><td class="wrap">${esc((en ? f.cause : f.oorzaak) || '–')}</td></tr>`).join('') + '</tbody>';
  $('fcOut').innerHTML = `<thead><tr><th>${esc(T('Code'))}</th><th>${esc(T('Knipperlicht'))}</th><th>${esc(T('Omschrijving'))}</th></tr></thead><tbody>` +
    FAULTS.buitenunit.map(f => `<tr><td class="mono">${f.code}</td><td>${esc(en ? f.led.replace('volgens buitenunit', 'per outdoor unit').replace('uit', 'off') : f.led)}</td><td class="wrap">${esc(en ? f.en : f.nl)}</td></tr>`).join('') + '</tbody>';
}
/* ---------------------------------------------------------------- 1.18.15: SCOP (seizoen vanaf 1 september, 30 en 7 dagen) */
function renderScop() {
  const sc = S.scop || {}, t = S.today || {};
  // buiten (1.18.16 op Trends): nu, gemiddelde van de Loria (ca. 8 uur), en vandaag gemiddeld met min en max
  const v = S.v;
  $('t_buiten').innerHTML = v.buiten == null ? '–' : `${NL(v.buiten, 1)}<span class="u">°C</span>`;
  if (v.buiten_gem != null) { $('t_bunote').firstChild.nodeValue = T('gemiddeld') + ' '; $('t_bu').textContent = NL(v.buiten_gem, 1) + ' °C'; }
  else { $('t_bunote').firstChild.nodeValue = T('buitenunit') + ' '; $('t_bu').textContent = NL(v.buitenunit, 0) + ' °C'; }
  $('t_tday').innerHTML = t.t_out_avg == null ? '–' : `${NL(t.t_out_avg, 1)}<span class="u">°C</span>`;
  $('t_tdaynote').textContent = t.t_out_min == null ? T('gemiddelde van vandaag') : T('min {0} · max {1}', NL(t.t_out_min, 1) + ' °C', NL(t.t_out_max, 1) + ' °C');
  // SCOP: seizoen (vanaf 1 september), 30 en 7 dagen; "geschat" zolang er dagen zonder stroommeting in zitten
  const one = (k, w, name) => {
    const est = !!w && w.meas < w.n;
    $('t_scop' + k + 'lbl').textContent = name;
    $('t_scop' + k).innerHTML = w ? (est ? '≈ ' : '') + NL(w.v, est ? 1 : 2) : '–';
    if (!w) { $('t_scop' + k + 'note').textContent = T('nog geen afgesloten dagen met stroomgegevens'); $('t_scop' + k + 'note2').textContent = ''; return; }
    const dt = ymdDate(w.from);
    $('t_scop' + k + 'note').textContent = (est ? T('geschat') + ' · ' : '') + T('vanaf {0} · {1}/{2} dagen gemeten', `${dt.getDate()} ${MONTHS[dt.getMonth()]}`, w.meas, w.n);
    $('t_scop' + k + 'note2').textContent = T('CV {0} · tapw. {1} kWh', NL(w.cv, 0), NL(w.sww, 0));
  };
  one('S', sc.season, T('SCOP seizoen'));
  one('30', sc.d30, T('SCOP 30 dagen'));
  one('7', sc.d7, T('SCOP 7 dagen'));
}
/* ---------------------------------------------------------------- 1.18.19: afwijkingsdetectie (Trends) */
function bandTxt(b) { return b <= 0 ? T('onder −6 °C') : b >= 8 ? T('boven 15 °C') : `${b * 3 - 9}…${b * 3 - 6} °C`; }
function renderAnom() {
  const a = S.anom; if (!a) { $('anomPanel').hidden = true; return; }
  $('anomPanel').hidden = false;
  if (document.activeElement !== $('anomOn')) $('anomOn').checked = !!a.on;
  const ST = {uit: ['off', 'uit'], leren: ['off', 'leert'], ok: ['ok', 'normaal'], afwijking: ['bad', 'afwijking'], weinig: ['off', 'te weinig gegevens']};
  const row = (name, o, fmt, unit) => {
    const [cls, txt] = ST[o.st] || ['off', o.st];
    const pct = o.pct == null ? '–' : (o.pct > 0 ? '+' : '') + NL(o.pct, 0) + ' %';
    return `<tr><td>${esc(name)}</td><td class="num">${o.ref == null ? '–' : esc(fmt(o.ref) + ' ' + unit)}</td><td class="num">${o.cur == null ? '–' : esc(fmt(o.cur) + ' ' + unit)}</td>` +
      `<td class="num">${pct}</td><td>${chip(cls, T(txt))}</td></tr>`;
  };
  const f = a.flow || {}, e = a.eff || {}, d = a.defr || {};
  $('anomTable').innerHTML = `<thead><tr><th>${esc(T('Controle'))}</th><th class="num">${esc(T('Normaal'))}</th><th class="num">${esc(T('Nu'))}</th><th class="num">${esc(T('Verschil'))}</th><th>${esc(T('Status'))}</th></tr></thead><tbody>` +
    row(T('Debiet (pompstand {0})', f.d ?? '–'), f, x => NL(x, 1), 'L/min') +
    row(e.d != null ? T('Warmte per % compressorlast ({0})', bandTxt(e.d)) : T('Warmte per % compressorlast'), e, x => NL(x * 1000, 0), 'W/%') +
    row(d.d != null ? T('Ontdooicycli per dag ({0})', bandTxt(d.d)) : T('Ontdooicycli per dag'), d, x => NL(x, 1), '') + '</tbody>';
  const until = a.learn_until ? new Date(a.learn_until * 1000) : null;
  $('anomInfo').textContent = !a.on ? T('Uitgeschakeld: er wordt niet geleerd en niet gemeld.') :
    until && until > new Date() ? T('Leert tot {0}. Ontdooien vergelijkt met de dagtotalen van vóór de laatste 7 dagen.', until.toLocaleDateString(LOC, {day: 'numeric', month: 'short'})) :
    T('Normaal vastgelegd. Na onderhoud (filter schoon, koudemiddel bijgevuld): opnieuw leren.');
}
$('anomOn').addEventListener('change', async e => {
  try { await api('/api/v1/config', {anom_on: e.target.checked}); banner(e.target.checked ? T('Afwijkingsdetectie aan.') : T('Afwijkingsdetectie uit.')); }
  catch (err) { banner(err.message, true); e.target.checked = !e.target.checked; }
});
$('anomRelearn').addEventListener('click', async () => {
  const b = $('anomRelearn');
  if (!b.dataset.arm) { b.dataset.arm = 1; b.textContent = T('Zeker? Klik nogmaals'); setTimeout(() => { delete b.dataset.arm; b.textContent = T('Opnieuw leren'); }, 4000); return; }
  delete b.dataset.arm; b.textContent = T('Opnieuw leren');
  try { await api('/api/v1/anomaly', {action: 'relearn'}); banner(T('Opnieuw leren gestart (14 dagen).')); } catch (err) { banner(err.message, true); }
});
function renderLife() {   // EEPROM-schrijfacties en levensduur (tabblad Systeem sinds 1.18.17; daarvoor Instellingen)
  if (view !== 'systeem') return;
  const fmtD = t => t ? new Date(t * 1000).toLocaleDateString(LOC, {day: 'numeric', month: 'short'}) : '–';
  const w = CTL?.writes, l = w?.life;
  if (l) {
    const used = l.total / l.budget_cycles * 100, yr = l.year_count, prev = l.prev_year_count;
    // tempo per jaar: gemeten sinds de start van de teller (min. 14 dagen om niet te jubelen), of vorig jaar als dat hoger is
    const days = l.since ? Math.max(14, (Date.now() / 1000 - l.since) / 86400) : 365;
    const perYear = Math.max(prev || 0, l.total / days * 365);
    $('szLife').innerHTML = [
      [T('Vandaag'), NL(w.total, 0), T('max. {0} per pagina', w.page_max)],
      [T('Dit jaar'), NL(yr, 0), T('budget {0}', NL(l.year_budget, 0))],
      [T('Totaal geteld'), NL(l.total, 0), l.since ? T('sinds {0}', fmtD(l.since)) : ''],
      [T('Levensduur gebruikt'), NL(used, 2) + ' %', T('van {0} cycli', NL(l.budget_cycles, 0))]
    ].map(([a, b, c]) => `<div class="kpi"><small>${esc(a)}</small><b>${esc(b)}</b><small>${esc(c)}</small></div>`).join('');
    const bar = $('szLifeBar'); bar.style.width = Math.min(100, Math.max(0.5, used)) + '%'; bar.className = used > 60 ? 'bad' : used > 30 ? 'warn' : '';
    $('szLifeTxt').textContent = perYear > 0 ? T('Bij {0} per jaar nog ruim {1} jaar (voorzichtige schatting). Geteld sinds versie 1.13.', NL(perYear, 0), NL((l.budget_cycles - l.total) / perYear, 0)) : T('Nog geen schrijfacties geteld.');
  }
}

/* ================================================================ slim stoken: plan, invoer, vandaag */
let SL = null;
async function loadSlim() {
  try { SL = await api('/api/v1/slim'); renderSlim(); } catch (e) { console.warn(e); }
}
setInterval(() => { if (view === 'slim') loadSlim(); }, 60000);
// planbalk: één cel per uur met planstrook bovenin en een prijsstaafje onderin
function planBar(el, hrsEl, cells) {
  const pr = cells.map(c => c.price).filter(x => x != null && isFinite(x));
  const lo = Math.min(...pr), hi = Math.max(...pr);
  el.innerHTML = cells.map(c => {
    const h = c.price == null || !pr.length ? 0 : 6 + 24 * (hi > lo ? (c.price - lo) / (hi - lo) : 0.5);
    const bc = c.cls < 0 ? 'pc' : c.cls > 0 ? 'pd' : '';
    return `<div class="${c.k}${c.q ? ' q' : ''}${c.s ? ' s' : ''}${c.now ? ' now' : ''}" title="${esc(c.title)}"><i></i>${h ? `<b class="${bc}" style="height:${h.toFixed(0)}px"></b>` : ''}</div>`;
  }).join('');
  hrsEl.innerHTML = cells.map((c, i) => `<span>${i % 3 === 0 ? c.hour : ''}</span>`).join('');
}
const euro = (x, d = 2) => x == null || !isFinite(x) ? '–' : '€ ' + NL(x, d);
function renderSlim() {
  const sl = SL; if (!sl) return;
  const t0 = sl.hour0 ? sl.hour0 * 1000 : Date.now();
  const cells = (sl.plan || []).map((p, i) => {
    const d = new Date(t0 + i * 36e5), h = d.getHours();
    return {k: p.c > 0 ? 'l' : 'p', q: false, price: p.p, cls: p.c, s: false, now: i === 0, hour: h,
      title: `${String(h).padStart(2, '0')}:00${p.p != null ? ' · ' + euro(p.p, 3) + '/kWh' : ''}${p.c > 0 ? ' · ' + T('duur') : p.c < 0 ? ' · ' + T('goedkoop') : ''}`};
  });
  planBar($('slimPlan'), $('slimHours'), cells);
  $('planNote').textContent = !sl.time_ok ? T('tijd nog onbekend') : sl.have_prices ? T('{0} uur bekend', sl.prices_ahead) : T('nog geen prijzen op loribus/invoer/prijzen');
  // invoer, met hoe oud elke waarde is
  const nw = sl.net_w, inp = S?.inputs;
  const until = sl.prices_until ? new Date(sl.prices_until * 1000).toLocaleString(LOC, {weekday: 'short', hour: '2-digit', minute: '2-digit'}) : '';
  const ago = s => s < 90 ? T('{0} s', s) : s < 5400 ? T('{0} min', Math.round(s / 60)) : T('{0} u', Math.round(s / 3600));
  const fresh = (age, val, lim) => age == null ? T('nog niets ontvangen') : (age > lim ? T('{0} · verouderd ({1} geleden)', val, ago(age)) : T('{0} · {1} geleden', val, ago(age)));
  const kv = [
    [T('Netvermogen'), fresh(inp?.net, nw != null ? NL(nw, 0) + ' W' + (nw < 0 ? T(' (teruglevering)') : '') : T('ontvangen'), 120)],
    [T('Prijzen'), sl.prices_ahead ? T('{0} uur vooruit, tot {1}', sl.prices_ahead, until) : fresh(inp?.prices, T('ontvangen'), 86400)],
    [T('Koudste kamer'), fresh(inp?.room_min, sl.room_min != null ? NL(sl.room_min, 1) + ' °C' : T('ontvangen'), 1800)],
    [T('Warmste kamer'), fresh(inp?.room_max, sl.room_max != null ? NL(sl.room_max, 1) + ' °C' : T('ontvangen'), 1800)],
    [T('Elektrisch vermogen'), fresh(inp?.elec, inp?.elec_w != null ? NL(inp.elec_w, 0) + ' W' : T('ontvangen'), 300)],
    [T('Bediening via MQTT'), inp?.ext_control ? T('aan (set/pauze werkt)') : T('uit (Instellingen → MQTT)')]];
  $('slimIn').innerHTML = kv.map(([k, x]) => `<dt>${esc(k)}</dt><dd>${esc(x)}</dd>`).join('');
  const td = sl.today || {};
  const dp = td.price_heat != null && td.price_day != null ? td.price_heat - td.price_day : null;
  $('slimToday').innerHTML = [
    [T('Compressorstarts'), NL(td.starts ?? S?.d?.starts, 0), ''],
    [T('Pauzes'), NL(td.pauses ?? 0, 0), `<small>${esc(T('automatisch {0} min', td.pause_auto_min ?? 0))}</small>`],
    [T('Warmte CV'), td.heat == null ? '–' : NL(td.heat, 1) + ' kWh', td.heat_expensive ? `<small>${esc(T('{0} kWh in dure uren', NL(td.heat_expensive, 1)))}</small>` : ''],
    [T('Prijs per kWh warmte'), euro(td.price_heat, 3), dp == null ? '' : `<small class="${dp <= 0 ? 'good' : 'bad'}">${esc(T('{0} t.o.v. daggemiddelde', (dp > 0 ? '+' : '−') + euro(Math.abs(dp), 3)))}</small>`]
  ].map(([l, v, x]) => `<div class="kpi"><small>${esc(l)}</small><b>${esc(v)}</b>${x}</div>`).join('');
}
$('pzCfgForm').addEventListener('submit', async e => {
  e.preventDefault();
  const body = {};
  e.target.querySelectorAll('input[name], select[name]').forEach(el => { body[el.name] = el.type === 'checkbox' ? el.checked : el.tagName === 'SELECT' ? el.value : Number(el.value); });
  $('pzCfgMsg').textContent = T('Opslaan…');
  try { await api('/api/v1/config', body); $('pzCfgMsg').textContent = T('Opgeslagen.'); loadCfg(); }
  catch (err) { $('pzCfgMsg').textContent = T('Niet opgeslagen: ') + err.message; }
});

/* ================================================================ instellingen */
let cfgCache = null;
async function loadCfg() {
  try {
    cfgCache = await api('/api/v1/config');
    for (const [k, v] of Object.entries(cfgCache)) {
      const el = $('c_' + k); if (!el) continue;
      if (el.type === 'checkbox') el.checked = !!v; else el.value = v ?? '';
    }
    $('watchList').value = (cfgCache.watch || []).map(c => c.match(/../g).join(' ')).join('\n');
    wtFmt = cfgCache.watch_fmt && typeof cfgCache.watch_fmt === 'object' ? cfgCache.watch_fmt : {};
    copFields();
    $('devname').textContent = cfgCache.hostname === 'loribus' ? 'Loribus' : cfgCache.hostname;
  } catch (e) { banner(T('Instellingen laden mislukt: ') + e.message, true); }
}
function copFields() {
  const on = $('c_cop_enabled').checked;
  ['c_elec_topic', 'c_elec_unit', 'c_energy_topic'].forEach(id => { $(id).disabled = !on; });
  copState();
}
function copState() {
  const el = $('copState'); if (!el) return;
  const want = $('c_cop_enabled').checked, on = S ? S.cop_on !== false : want;
  if (cfgCache && want !== !!cfgCache.cop_enabled) { el.textContent = T('Opslaan en herstart nodig om dit toe te passen.'); return; }
  if (!on) { el.textContent = T('Uit: COP en elektrisch verbruik worden niet getoond.'); return; }
  if (S && !S.sys.mqtt_on) { el.textContent = T('Aan, maar MQTT staat uit. Zet MQTT aan om stroomgegevens te ontvangen.'); return; }
  const src = S ? S.el_src : 0;
  el.textContent = src === 2 ? T('Aan. Ontvangt meterstand en vermogen via MQTT.') : src === 1 ? T('Aan. Ontvangt vermogen ({0} W); verbruik wordt uit het vermogen berekend.', NL(S.d.p_el, 0)) : T('Aan. Wacht op stroomgegevens via MQTT…');
}
$('c_cop_enabled').addEventListener('change', copFields);
// registeronderzoek: vermoedelijke instellingen (05 xx xx = huidige waarde, 1 byte) in de volglijst zetten
const PROBE_CODES = ['051230', '051231', '051232', '051233', '051234', '051235', '051237', '051238', '051239', '05123A', '050000', '051330', '051E76', '05127A'];
$('watchProbe').addEventListener('click', () => {
  const have = $('watchList').value.split(/\n/).map(s => s.replace(/\s/g, '').toUpperCase()).filter(Boolean);
  const add = PROBE_CODES.filter(c => !have.includes(c)).map(c => c.match(/../g).join(' '));
  $('watchList').value = [...$('watchList').value.split(/\n/).filter(s => s.trim()), ...add].slice(0, 32).join('\n');
  banner(T('{0} codes toegevoegd; klik op Opslaan om ze te volgen.', add.length));
});
$('cfgForm').addEventListener('submit', async e => {
  e.preventDefault();
  const body = {};
  e.target.querySelectorAll('input[name], select[name]').forEach(el => {
    body[el.name] = el.type === 'checkbox' ? el.checked : el.type === 'number' ? Number(el.value) : el.value;
  });
  $('cfgMsg').textContent = T('Opslaan…');
  try {
    const r = await api('/api/v1/config', body);
    $('cfgMsg').textContent = r.reboot ? T('Opgeslagen. Loribus herstart en is over ongeveer 15 s terug.') : T('Opgeslagen.');
    if (r.reboot) setTimeout(() => location.reload(), 15000); else loadCfg();
  } catch (err) { $('cfgMsg').textContent = T('Niet opgeslagen: ') + err.message; }
});
$('scanBtn').addEventListener('click', async () => {
  $('scanBtn').disabled = true; $('scanBtn').textContent = T('Zoeken…');
  for (let i = 0; i < 12; i++) {
    try { const r = await api('/api/v1/wifiscan'); if (r.nets) { $('ssids').innerHTML = r.nets.sort((a, b) => b.rssi - a.rssi).map(n => `<option value="${esc(n.ssid)}">${n.rssi} dBm${n.open ? ' (open)' : ''}</option>`).join(''); break; } } catch (e) { break; }
    await new Promise(r => setTimeout(r, 1200));
  }
  $('scanBtn').disabled = false; $('scanBtn').textContent = T('Zoeken');
  $('c_wifi_ssid').focus();
});

/* ================================================================ systeem */
// Datum en tijd van de Loria (C4 77 76 jaar, C4 77 79 maand/dag, C4 77 86 klok) en de afwijking t.o.v. Loribus
function loriaClock() {
  const v = S.v || {};
  if (v.klok == null) return '–';
  const hh = Math.floor(v.klok / 100), mm = Math.round(v.klok % 100);
  if (v.jaar == null || v.maanddag == null) return fmtClock(v.klok);
  const mon = Math.floor(v.maanddag / 100), day = Math.round(v.maanddag % 100);
  const lt = new Date(v.jaar, mon - 1, day, hh, mm);
  let txt = lt.toLocaleString(LOC, {weekday: 'short', day: 'numeric', month: 'short', year: 'numeric', hour: '2-digit', minute: '2-digit'});
  if (S.t > 1.7e9) {
    const now = new Date(S.t * 1000), diff = Math.round((lt - new Date(now.getFullYear(), now.getMonth(), now.getDate(), now.getHours(), now.getMinutes())) / 60000);
    txt += Math.abs(diff) < 2 ? T(' · gelijk met Loribus') : diff > 0 ? T(' · loopt {0} min voor', diff) : T(' · loopt {0} min achter', -diff);
  }
  return txt;
}
function renderSystem() {
  if (!S) return;
  const s = S.sys, b = s.bus, up = s.uptime;
  const dur = T('{0} d {1} u {2} min', Math.floor(up / 86400), Math.floor(up % 86400 / 3600), Math.floor(up % 3600 / 60));
  const kv = (o) => Object.entries(o).map(([k, v]) => `<dt>${esc(T(k))}</dt><dd>${esc(v)}</dd>`).join('');
  $('sysKv').innerHTML = kv({'Firmware': `${s.version} (${TX(s.ota || 'goedgekeurd')})`, 'Actief sinds': dur, 'IP-adres': s.ip || '–', 'WiFi': s.ap ? T('noodnetwerk actief') : `${s.ssid} (${s.rssi} dBm)`,
    'MQTT': !s.mqtt_on ? T('staat uit') : (s.mqtt ? T('verbonden') : T('niet verbonden')) + (s.discovery ? T(', discovery aan') : ''), 'USB-spanning': NL(s.usb, 2) + ' V', 'Vrij geheugen': T('{0} kB intern, {1} kB PSRAM', Math.round(s.heap / 1024), Math.round(s.psram / 1024)),
    'Firmware Loria': S.v.loria_firmware == null ? '–' : S.v.loria_firmware.toFixed(2), 'Klok Loria': loriaClock(), 'Dagtotalen bewaard': s.days, 'Totaal warmte': T('CV {0} kWh, tapwater {1} kWh', NL(S.d.tot_cv, 0), NL(S.d.tot_sww, 0)), 'Totaal elektrisch': NL(S.d.tot_el, 1) + ' kWh'});
  const pct = b.req ? (b.ok / b.req * 100) : 0;
  $('busKv').innerHTML = kv({'Status': S.online ? 'online' : 'offline', 'Vragen': b.req, 'Geldige antwoorden': `${b.ok} (${NL(pct, 1)} %)`, 'Geen antwoord': b.timeout,
    'CRC-fouten': b.crc, 'Foutcodes van Loria': b.exc, 'Rondes': b.rounds, 'Adres': cfgCache?.loria_addr ?? '–', 'Instelling': '19200 baud, 8N1'});
}
$('fwForm').addEventListener('submit', e => {
  e.preventDefault();
  const f = $('fwFile').files[0];
  if (!f) { $('fwMsg').textContent = T('Kies eerst een firmware.bin.'); return; }
  if (DEMO) { $('fwMsg').textContent = T('In de demo wordt niets geüpload.'); return; }
  const fd = new FormData(); fd.append('firmware', f, f.name);
  const x = new XMLHttpRequest();
  $('fwProg').hidden = false;
  x.upload.onprogress = ev => { if (ev.lengthComputable) $('fwProg').value = ev.loaded / ev.total * 100; };
  x.onload = () => { let r = {}; try { r = JSON.parse(x.responseText); } catch (_) {}
    $('fwMsg').textContent = x.status === 200 ? T('Klaar. Loribus herstart; de pagina laadt over 20 s opnieuw.') : T('Mislukt: ') + (r.error || x.status);
    if (x.status === 200) setTimeout(() => location.reload(), 20000); };
  x.onerror = () => { $('fwMsg').textContent = T('Upload afgebroken bij {0} %. Controleer de wifi-verbinding en probeer opnieuw.', Math.round($('fwProg').value)); };
  x.open('POST', '/api/v1/update'); x.send(fd);
  $('fwMsg').textContent = T('Uploaden…');
});
$('rebootBtn').addEventListener('click', async () => {
  const b = $('rebootBtn');
  if (!b.dataset.arm) { b.dataset.arm = 1; b.textContent = T('Klik nogmaals om te herstarten'); setTimeout(() => { delete b.dataset.arm; b.textContent = T('Loribus herstarten'); }, 4000); return; }
  try { await api('/api/v1/restart', {}); banner(T('Loribus herstart…')); } catch (e) { banner(e.message, true); }
});

/* ================================================================ bediening */
$('ledSw').addEventListener('change', e => api('/api/v1/leds', {on: e.target.checked}).catch(err => banner(err.message, true)));
$('writeSw').addEventListener('change', e => api('/api/v1/write', {enabled: e.target.checked}).catch(err => banner(err.message, true)));
$('spVal').addEventListener('input', () => { render.spTouched = true; });
$('spForm').addEventListener('submit', e => { e.preventDefault(); render.spTouched = false; ctlWrite('kamer', parseFloat($('spVal').value)); });
$('watchSave').addEventListener('click', async () => {
  const codes = $('watchList').value.split(/\n/).map(l => l.replace(/\s+/g, '').toUpperCase()).filter(Boolean).map(c => c.length === 8 && c.startsWith('41') ? c.slice(2) : c);
  const bad = codes.find(c => !/^[0-9A-F]{6}$/.test(c));
  if (bad) { banner(T('"{0}" is geen geldige code (3 bytes hex)', bad), true); return; }
  try { await api('/api/v1/config', {watch: codes.slice(0, 32)}); banner(T('Volglijst opgeslagen; de waarden komen na de volgende ronde.')); loadCfg(); }
  catch (err) { banner(err.message, true); }
});
/* ================================================================ volglijst: weergave per code en trend (1-minuutwaarden) */
// weergave van de ruwe 2 bytes [b0 b1] (u16 = b0·256 + b1). Bij 87-codes is b0 = adres+1, b1 = adres.
const WFMT = {
  u16: 'u16', s16: 's16', s16_10: 's16 ÷ 10', u16_10: 'u16 ÷ 10', hi: 'hoge byte', lo: 'lage byte', be: 'bytes omgedraaid', be_10: 'bytes omgedraaid ÷ 10',
  mmss: 'timer min:s → min', hhmm: 'timer u:min → uur', kw32: 'teller 0,01 Wh → kW (met code+2)', kwh32: 'teller 0,01 Wh → kWh (met code+2)'};
const WUNIT = {mmss: 'min', hhmm: 'u', kw32: 'kW', kwh32: 'kWh'};
const WCOL = ['--sup', '--ret', '--dhw', '--pow', '--out', '--tgt', '--cop', '--bsp', '--el', '--accent'];
// RAM-vondsten uit de dumps van 29 nov 2026 (zie Loria_registers_bekend.csv)
const WT_FINDS = {
  '87F4D4': {n: 'Compressor % (F4D5)', f: 'hi', a: 'l', t: true},
  '87FCD0': {n: 'Vraag CV (FCD0)', f: 'lo', a: 'l', t: true},
  '87FCD4': {n: 'Vraag tapwater (FCD4)', f: 'lo', a: 'l', t: true},
  '87FCDC': {n: 'Warmte CV (FCDC-teller)', f: 'kw32', a: 'r', t: true},
  '87FCDE': {n: 'FCDC hoog woord', f: 'u16', a: 'l', t: false},
  '87FCE4': {n: 'Warmte tapwater (FCE4-teller)', f: 'kw32', a: 'r', t: true},
  '87FCE6': {n: 'FCE4 hoog woord', f: 'u16', a: 'l', t: false},
  '87F1E8': {n: 'Pauze par. 36, restduur (F1E8, s)', f: 'u16', a: 'l', t: true},
  '87F1A2': {n: 'Start-tot-start-timer 10 min (F1A2)', f: 'mmss', a: 'l', t: false},
  '87F1A4': {n: 'Timer 3 min na stop (F1A4)', f: 'mmss', a: 'l', t: false},
  '87F68C': {n: 'Status F68C (hoog 0x20 CV / 0x50 tapwater, laag 0x08 compressor aan)', f: 'u16', a: 'l', t: false}};
let wtFmt = {};                       // uit de instellingen (watch_fmt)
const wfmt = c => ({n: '', f: 'u16', a: 'l', t: false, ...(wtFmt[c] || {})});
const wname = c => wfmt(c).n || c.match(/../g).join(' ');
const partner = c => (parseInt(c, 16) + 2).toString(16).toUpperCase().padStart(6, '0');   // code + 2 = hoog woord
function wdec(v, f) {
  if (v == null) return null;
  const s = v > 32767 ? v - 65536 : v, hi = v >> 8, lo = v & 255, be = lo * 256 + hi;
  switch (f) {
    case 's16': return s; case 's16_10': return s / 10; case 'u16_10': return v / 10;
    case 'hi': return hi; case 'lo': return lo; case 'be': return be; case 'be_10': return (be > 32767 ? be - 65536 : be) / 10;
    case 'mmss': case 'hhmm': return hi + lo / 60;
    default: return v;
  }
}
const wdecs = f => ({s16_10: 1, u16_10: 1, be_10: 1, mmss: 2, hhmm: 2, kw32: 2, kwh32: 3}[f] ?? 0);
const rawU16 = raw => { const b = (raw || '').split(' ').filter(Boolean).map(h => parseInt(h, 16)); return b.length >= 2 ? b[0] * 256 + b[1] : b.length ? b[0] : null; };
// live-waarde voor de tabel (teller → kWh; kW kan alleen uit de trend)
function wlive(code, f) {
  const w = S?.watch || [], x = w.find(y => y.code === code); if (!x || x.err || !x.raw) return null;
  if (f === 'kw32' || f === 'kwh32') { const h = w.find(y => y.code === partner(code)); if (!h || h.err || !h.raw) return null; return (rawU16(h.raw) * 65536 + rawU16(x.raw)) / 1e5; }
  return wdec(rawU16(x.raw), f);
}
function renderWatch() {
  const w = S?.watch || [], tb = $('watchTable');
  const sig = w.map(x => x.code).join(',') + '|' + JSON.stringify(wtFmt) + '|' + LANG;
  if (tb.dataset.sig !== sig) {        // opbouw alleen als de lijst of de weergave verandert (invoer niet overschrijven)
    tb.dataset.sig = sig;
    tb.innerHTML = w.length ? `<thead><tr><th>Code</th><th>${T('Naam')}</th><th>${T('Weergave')}</th><th>${T('As')}</th><th>${T('In Trends')}</th><th>${T('Ruw')}</th><th class="num">u16</th><th class="num">${T('Waarde')}</th></tr></thead><tbody>` + w.map(x => {
      const o = wfmt(x.code);
      return `<tr data-code="${x.code}"><td class="mono">${x.code}</td>
        <td><input class="wn" value="${esc(o.n)}" maxlength="40" placeholder="${esc(T('naam'))}" aria-label="${esc(T('Naam'))}"></td>
        <td><select class="wf" aria-label="${esc(T('Weergave'))}">${Object.entries(WFMT).map(([k, v]) => `<option value="${k}"${k === o.f ? ' selected' : ''}>${esc(T(v))}</option>`).join('')}</select></td>
        <td><select class="wa" aria-label="${esc(T('As'))}"><option value="l"${o.a !== 'r' ? ' selected' : ''}>${T('links')}</option><option value="r"${o.a === 'r' ? ' selected' : ''}>${T('rechts')}</option></select></td>
        <td><input type="checkbox" class="wt"${o.t ? ' checked' : ''} aria-label="${esc(T('In Trends'))}"></td>
        <td class="mono wr"></td><td class="num wu"></td><td class="num wv"></td></tr>`;
    }).join('') + '</tbody>' : `<tbody><tr><td>${T('De volglijst is leeg.')}</td></tr></tbody>`;
  }
  tb.querySelectorAll('tr[data-code]').forEach(tr => {
    const x = w.find(y => y.code === tr.dataset.code); if (!x) return;
    const f = tr.querySelector('.wf').value, v = wlive(x.code, f);
    tr.querySelector('.wr').textContent = x.err ? (x.exc ? T('fout {0}', x.exc) : T('geen antwoord')) : (x.raw || '');
    tr.querySelector('.wu').textContent = rawU16(x.raw) ?? '–';
    tr.querySelector('.wv').textContent = v == null ? '–' : NL(v, f === 'kw32' ? 3 : wdecs(f)) + ' ' + T(f === 'kw32' ? 'kWh' : (WUNIT[f] || ''));
  });
}
$('wtFmtSave').addEventListener('click', async () => {
  const f = {...wtFmt};
  $('watchTable').querySelectorAll('tr[data-code]').forEach(tr => {
    f[tr.dataset.code] = {n: tr.querySelector('.wn').value.trim(), f: tr.querySelector('.wf').value, a: tr.querySelector('.wa').value, t: tr.querySelector('.wt').checked};
  });
  const keep = new Set(cfgCache?.watch || []);          // alleen codes die in de volglijst staan bewaren
  Object.keys(f).forEach(k => { if (!keep.has(k)) delete f[k]; });
  try { await api('/api/v1/config', {watch_fmt: f}); wtFmt = f; banner(T('Weergave opgeslagen.')); renderWatch(); drawWt(); drawWtDet(); }
  catch (err) { banner(err.message, true); }
});
$('watchFinds').addEventListener('click', async () => {
  const list = [...(cfgCache?.watch || [])], f = {...wtFmt};
  for (const [c, o] of Object.entries(WT_FINDS)) { if (!list.includes(c) && list.length < 32) list.push(c); if (list.includes(c) && !f[c]) f[c] = o; }
  try { await api('/api/v1/config', {watch: list, watch_fmt: f}); banner(T('Dump-vondsten staan in de volglijst; de eerste trendwaarde komt binnen 2 minuten.')); await loadCfg(); renderWatch(); }
  catch (err) { banner(err.message, true); }
});

// trend ophalen: kop 268 bytes, daarna rijen van 72 bytes (t, geldig-masker, 32 × u16)
const wtCache = {};                   // per aantal uren: {at, d}
async function loadWt(h) {
  const c = wtCache[h];
  if (c && Date.now() - c.at < 55000) return c.d;
  let buf; try { buf = await api('/api/v1/watchtrend?h=' + h); } catch (e) { console.warn(e); return c?.d || null; }
  if (!(buf instanceof ArrayBuffer) || buf.byteLength < 268) return null;
  const dv = new DataView(buf), n = dv.getUint32(8, true), cols = {};
  for (let k = 0; k < 32; k++) { const code = dv.getUint32(12 + 4 * k, true); if (code) cols[code.toString(16).toUpperCase().padStart(6, '0')] = {k, since: dv.getUint32(140 + 4 * k, true)}; }
  const t = new Array(n), mask = new Array(n), raw = new Array(n);
  for (let i = 0, o = 268; i < n && o + 72 <= buf.byteLength; i++, o += 72) { t[i] = dv.getUint32(o, true); mask[i] = dv.getUint32(o + 4, true); raw[i] = o + 8; }
  const col = code => { const cc = cols[code]; if (!cc) return null; const out = new Array(n);
    for (let i = 0; i < n; i++) out[i] = (mask[i] >>> cc.k & 1) && t[i] >= cc.since ? dv.getUint16(raw[i] + 2 * cc.k, true) : null; return out; };
  const d = {t, col, cache: {}};
  wtCache[h] = {at: Date.now(), d};
  return d;
}
function wtValues(d, code) {
  const f = wfmt(code).f, key = code + f;
  if (d.cache[key]) return d.cache[key];
  const lo = d.col(code); let out;
  if (!lo) out = d.t.map(() => null);
  else if (f === 'kw32' || f === 'kwh32') {
    const hi = d.col(partner(code)) || d.t.map(() => null);
    const cnt = lo.map((v, i) => v == null || hi[i] == null ? null : hi[i] * 65536 + v);
    if (f === 'kwh32') out = cnt.map(v => v == null ? null : v / 1e5);
    else out = cnt.map((v, i) => {           // kW = Δ(0,01 Wh) × 0,036 / Δt(s); telling loopt elke minuut
      if (v == null || i === 0 || cnt[i - 1] == null) return null;
      const dt = d.t[i] - d.t[i - 1]; if (dt <= 0 || dt > 300) return null;
      const kw = (v - cnt[i - 1]) * 0.036 / dt;
      return kw < 0 || kw > 40 ? null : kw;   // middernacht (teller naar 0) of half bijgewerkte teller
    });
  } else out = lo.map(v => wdec(v, f));
  d.cache[key] = out;
  return out;
}
function wtCfg(d, codes, id, fromS, toS) {
  const seen = charts[id]?.series || [];
  // hoge woorden van een 32-bit teller standaard verbergen (ze zitten al in de kW/kWh-lijn)
  const helpers = new Set(codes.filter(c => wfmt(c).f.endsWith('32')).map(partner));
  const anyR = codes.some(c => wfmt(c).a === 'r'), unitOf = cs => { const u = [...new Set(cs.map(c => WUNIT[wfmt(c).f] || ''))]; return u.length === 1 ? u[0] : ''; };
  return {type: 'line', x: d.t.map(s => s * 1000), xMin: fromS * 1000, xMax: toS * 1000, maxGap: 180000,
    yUnit: unitOf(codes.filter(c => wfmt(c).a !== 'r')) || ' ', y2Unit: anyR ? unitOf(codes.filter(c => wfmt(c).a === 'r')) : '',
    series: codes.map((c, i) => { const o = wfmt(c); return {key: c, name: wname(c), color: WCOL[i % WCOL.length], axis: o.a === 'r' ? 'r' : 'l', data: wtValues(d, c), unit: WUNIT[o.f] || '', dec: wdecs(o.f), width: 1.6,
      hidden: seen.find(s => s.key === c)?.hidden ?? helpers.has(c)}; })};
}
let wtH = 4;
async function drawWt() {
  if (view !== 'registers') return;
  const codes = cfgCache?.watch || [];
  const d = await loadWt(wtH);
  const now = Date.now() / 1000;
  if (!d || !codes.length) { drawChart('cWt', {type: 'line', x: [], series: []}); $('lgWt').innerHTML = ''; $('wtHint').textContent = codes.length ? T('Nog geen trendwaarden.') : T('Zet eerst codes in de volglijst.'); return; }
  drawChart('cWt', wtCfg(d, codes, 'cWt', now - wtH * 3600, now));
  legend('lgWt', 'cWt', 'line');
  const kwNo = codes.filter(c => wfmt(c).f.endsWith('32') && !(cfgCache.watch || []).includes(partner(c)));
  $('wtHint').textContent = T('{0} minuutwaarden in deze periode. Klik op een naam om de lijn aan of uit te zetten.', d.t.length) +
    (kwNo.length ? ' ' + T('Let op: voor {0} ontbreekt code+2 (hoog woord) in de volglijst.', kwNo.join(', ')) : '');
}
async function drawWtDet() {
  if (view !== 'trends') return;
  const codes = (cfgCache?.watch || []).filter(c => wfmt(c).t);
  $('wtDetBox').hidden = !codes.length;
  if (!codes.length) return;
  const h = Math.min(rangeH, 168), d = await loadWt(h);
  if (!d) return;
  const now = Date.now() / 1000;
  drawChart('cWtDet', wtCfg(d, codes, 'cWtDet', now - rangeH * 3600, now));
  legend('lgWtDet', 'cWtDet', 'line');
  $('wtDetHint').textContent = rangeH > 168 ? T('De volglijst bewaart 7 dagen; ouder is leeg.') : T('Minuutwaarden van de volglijst (Registers → Volglijst: weergave en trend).');
}
document.querySelectorAll('#wtSeg button').forEach(b => b.onclick = () => {
  document.querySelectorAll('#wtSeg button').forEach(x => x.setAttribute('aria-pressed', String(x === b))); wtH = +b.dataset.h; drawWt(); });
$('wtCsv').addEventListener('click', async () => {
  const d = await loadWt(wtH), codes = cfgCache?.watch || [];
  if (!d || !d.t.length) { banner(T('Nog geen trendwaarden.'), true); return; }
  const dec = v => v == null ? '' : String(+v.toFixed(4)).replace('.', ',');
  const rows = [['tijd', ...codes.map(c => `${wname(c)} [${c} ${wfmt(c).f}]`), ...codes.map(c => `u16 ${c}`)].join(';')];
  const vals = codes.map(c => wtValues(d, c)), raws = codes.map(c => d.col(c) || []);
  for (let i = 0; i < d.t.length; i++) {
    const dt = new Date(d.t[i] * 1000), ts = `${dt.getFullYear()}-${String(dt.getMonth() + 1).padStart(2, '0')}-${String(dt.getDate()).padStart(2, '0')} ${String(dt.getHours()).padStart(2, '0')}:${String(dt.getMinutes()).padStart(2, '0')}`;
    rows.push([ts, ...vals.map(v => dec(v[i])), ...raws.map(r => r[i] ?? '')].join(';'));
  }
  const a = document.createElement('a'); a.href = URL.createObjectURL(new Blob(['\ufeff' + rows.join('\n')], {type: 'text/csv'}));
  a.download = `loribus_volglijst_${wtH}u.csv`; a.click(); setTimeout(() => URL.revokeObjectURL(a.href), 5000);
});
$('wtClear').onclick = async () => {
  const b = $('wtClear'); if (!b.dataset.arm) { b.dataset.arm = 1; b.textContent = T('Zeker wissen?'); setTimeout(() => { delete b.dataset.arm; b.textContent = T('Trend wissen'); }, 4000); return; }
  try { await api('/api/v1/watchtrend', {action: 'clear'}); Object.keys(wtCache).forEach(k => delete wtCache[k]); banner(T('Trend gewist')); setTimeout(drawWt, 800); } catch (err) { banner(err.message, true); }
};
setInterval(() => { if (view === 'registers') drawWt(); if (view === 'trends') drawWtDet(); }, 60000);


/* ================================================================ tabbladen */
function route() {
  const h = location.hash.replace('#', '') || 'overzicht';
  view = ['overzicht', 'schema', 'bediening', 'trends', 'slim', 'registers', 'instellingen', 'systeem'].includes(h) ? h : 'overzicht';
  document.querySelectorAll('.view').forEach(v => v.hidden = v.id !== 'v-' + view);
  document.querySelectorAll('.tabs a').forEach(a => a.setAttribute('aria-current', a.getAttribute('href') === '#' + view ? 'page' : 'false'));
  if (view === 'overzicht') { drawRecent(); drawUse(); loadCtl(); }
  if (view === 'bediening') { loadCtl(); renderCtl(); loadWrites(); }
  if (view === 'trends') { renderComp(); loadDays(); drawRecent(); if (!cfgCache) loadCfg().then(drawWtDet); }
  if (view === 'registers') { loadRegs(); renderWatch(); (cfgCache ? Promise.resolve() : loadCfg()).then(() => { renderWatch(); drawWt(); }); if (xPin) xPoll(); }
  else if (xPin) xLock(true);           // expert-schrijven weer vergrendelen zodra je het tabblad verlaat
  if (view === 'instellingen') { loadCfg(); loadCtl(); }   // 1.18.7: installateursinstellingen
  if (view === 'schema' && S) drawSchema(S.v, S.d);
  if (view === 'systeem') { renderSystem(); loadCtl().then(renderLife); }   // 1.18.17: levensduur staat hier
  if (view === 'slim') { (cfgCache ? Promise.resolve() : loadCfg()).then(() => loadCtl()); loadSlim(); }
}
window.addEventListener('hashchange', route);
document.querySelectorAll('#rangeSeg button').forEach(b => b.onclick = () => {
  document.querySelectorAll('#rangeSeg button').forEach(x => x.setAttribute('aria-pressed', String(x === b))); rangeH = +b.dataset.h; drawRecent(); });
document.querySelectorAll('#tPeriod button').forEach(b => b.onclick = () => {
  document.querySelectorAll('#tPeriod button').forEach(x => x.setAttribute('aria-pressed', String(x === b))); tPeriod = b.dataset.p; drawTrends(); });
$('tMetric').onchange = e => { tMetric = e.target.value; drawTrends(); };
$('tYear').onchange = e => { tYear = +e.target.value; drawTrends(); };
let rz; window.addEventListener('resize', () => { clearTimeout(rz); rz = setTimeout(() => { Object.keys(charts).forEach(id => { if (!$(id).hidden && $(id).offsetParent) redraw(id); }); }, 150); });
function redraw(id) { charts[id].scatter ? drawScatter(id, charts[id]) : drawChart(id, charts[id]); }
matchMedia('(prefers-color-scheme: dark)').addEventListener('change', () => Object.keys(charts).forEach(redraw));
setInterval(() => { if (view === 'registers') loadRegs(); }, 5000);
['cTemp', 'cUse', 'cDet', 'cPow', 'cWt', 'cWtDet', 'cTrend', 'cYears'].forEach(hookHover);

/* ================================================================ demo (alleen met ?demo) */
const Demo = (() => {
  const rnd = (a) => (Math.random() * 2 - 1) * a;
  const now = () => Math.floor(Date.now() / 1000);
  const dAnom = {relearn: false};
  let st, rec5 = [], dayRecs = [], watch = Object.keys(WT_FINDS), write = false, writeAt = 0, leds = true, room = 20;
  function outT(t) { const d = new Date(t * 1000); const doy = (d - new Date(d.getFullYear(), 0, 0)) / 864e5; return 10.5 - 7.5 * Math.cos(2 * Math.PI * (doy - 20) / 365) + 2.5 * Math.sin(2 * Math.PI * (d.getHours() - 9) / 24); }
  function build() {
    const t0 = now() - 14 * 86400; let dhw = 48;
    for (let t = Math.floor(t0 / 300) * 300; t <= now(); t += 300) {
      const o = outT(t) + rnd(0.6), h = new Date(t * 1000).getHours(), sww = (h === 14 && new Date(t * 1000).getMinutes() < 35);
      const tgt = sww ? 55 : 29 + (12 - o) * 0.35, sup = sww ? 50 + rnd(2) : tgt - 0.4 + rnd(0.5), ret = sww ? sup - 4 : sup - 0.75 - Math.max(0, (8 - o) * 0.05) + rnd(.15);
      dhw = sww ? Math.min(52, dhw + 2.2) : Math.max(41, dhw - 0.03);
      const flow = 15.4 + rnd(0.3), pth = flow / 60 * 4.18 * (sup - ret), cop = sww ? 2.4 : 3.1 + o * 0.07;
      const defr = !sww && o < 6 && new Date(t * 1000).getMinutes() < 5 && h % 3 === 0;
      rec5.push({t, sup: defr ? ret - 2.5 : sup, ret, dhw, out: o, tgt, flow, pth: defr ? -1.2 : pth, pel: pth > 0 ? pth / cop : 0.02, fase: sww ? 7 : 3, stap: 3, defr});
    }
    const start = new Date(); start.setFullYear(start.getFullYear() - 2); start.setMonth(8, 1);
    for (let d = new Date(start); d < new Date(new Date().toDateString()); d.setDate(d.getDate() + 1)) {
      const doy = (d - new Date(d.getFullYear(), 0, 0)) / 864e5, ta = 10.5 - 7.5 * Math.cos(2 * Math.PI * (doy - 20) / 365) + rnd(3);
      const cv = Math.max(0, (16.5 - ta) * 2.9 + rnd(2.5)), sww = 2.1 + rnd(0.4), cop = Math.max(2.2, 3.0 + ta * 0.08 + rnd(0.2));
      const el = d.getFullYear() * 100 + d.getMonth() >= 202611 - 100 ? (cv + sww) / cop : 0;
      dayRecs.push({ymd: d.getFullYear() * 10000 + (d.getMonth() + 1) * 100 + d.getDate(), cv, sww, el, tavg: ta, tmin: ta - 3 - Math.random() * 2, tmax: ta + 3 + Math.random() * 2,
        defr: ta < 7 ? Math.round(Math.max(0, (7 - ta) * 1.4 + rnd(1.5))) : 0, sup: 27 + Math.max(0, 12 - ta) * 0.35, dhw: 45, starts: Math.round(Math.max(1, cv > 5 ? 4 + rnd(3) : 2 + rnd(2))), comp: Math.min(1440, (cv + sww) / 1.1 * 60), swwm: 35, samples: 1440, est: (new Date() - d) / 864e5 < 13});
    }
  }
  // 1.18.15: SCOP zoals de firmware: afgesloten dagen met stroom, seizoen vanaf 1 september, 30 en 7 dagen
  function demoScop() {
    const n = new Date(), ymd = n.getFullYear() * 10000 + (n.getMonth() + 1) * 100 + n.getDate();
    const from = (n.getMonth() >= 8 ? n.getFullYear() : n.getFullYear() - 1) * 10000 + 901;
    const win = f => { const w = {cv: 0, sww: 0, el: 0, n: 0, meas: 0, from: 0};
      dayRecs.forEach(d => { if (d.ymd >= ymd || !(d.el > 0.05) || !f(d)) return; w.cv += d.cv; w.sww += d.sww; w.el += d.el; w.n++; if (!d.est) w.meas++; if (!w.from || d.ymd < w.from) w.from = d.ymd; });
      return w.n ? {...w, v: (w.cv + w.sww) / w.el} : null; };
    const age = d => Math.round((n - new Date(Math.floor(d.ymd / 10000), Math.floor(d.ymd / 100) % 100 - 1, d.ymd % 100)) / 864e5);
    return {season: win(d => d.ymd >= from), d30: win(d => age(d) <= 30), d7: win(d => age(d) <= 7)};
  }
  function enc5() {
    const b = new ArrayBuffer(rec5.length * 24), v = new DataView(b);
    rec5.forEach((p, i) => { const o = i * 24, s = x => Math.round(x * 10);
      v.setUint32(o, p.t, true); v.setInt16(o + 4, s(p.sup), true); v.setInt16(o + 6, s(p.ret), true); v.setInt16(o + 8, s(p.dhw), true); v.setInt16(o + 10, s(p.out), true);
      v.setInt16(o + 12, s(p.tgt), true); v.setUint16(o + 14, s(p.flow), true); v.setInt16(o + 16, Math.round(p.pth * 1000), true); v.setInt16(o + 18, Math.round(p.pel * 1000), true);
      v.setUint8(o + 20, p.fase); v.setUint8(o + 21, p.stap); v.setUint8(o + 22, p.defr ? 1 : 0); v.setUint8(o + 23, 0x0F); });
    return b;
  }
  function encDays() {
    const b = new ArrayBuffer(dayRecs.length * 48), v = new DataView(b);
    dayRecs.forEach((d, i) => { const o = i * 48; v.setUint32(o, d.ymd, true);
      [d.cv, d.sww, d.el, d.tavg, d.tmin, d.tmax, d.sup, d.dhw].forEach((x, k) => v.setFloat32(o + 4 + k * 4, x, true));
      v.setUint16(o + 36, d.starts, true); v.setUint16(o + 38, d.comp, true); v.setUint16(o + 40, d.swwm, true); v.setUint16(o + 42, d.samples, true); v.setUint16(o + 44, d.est ? 2 : 0, true); v.setUint8(o + 46, d.defr); v.setUint8(o + 47, d.defr * 6); });
    return b;
  }
  // testhaak in de demo: loribusDemoSet({fase, comp, sww, defrost, online, v: {...}, d: {...}}) zet een toestand vast
  let override = null;
  function state() {
    const s = baseState(); if (!override) return s;
    const o = override;
    return {...s, ...o, v: {...s.v, ...(o.v || {})}, d: {...s.d, ...(o.d || {})}};
  }
  // expert-schrijven in de demo: klein nepgeheugen
  const xMem = {'8247': 200, '8200': 45}; let xs = {state: 'idle', addr: '8247', new: 0, old: null, back: null, echo: '', echo_ok: false, result: '', msg: ''};
  function demoExpert(b) {
    if (!b) {
      if (xs.kind >= 0 && xs.t0) {                     // demo-test: volgmetingen over de tijd
        const since = (Date.now() - xs.t0) / 1000 * 20;  // 20× versneld
        xs.follow = [1, 5, 15, 30, 60, 120].filter(t => t <= since).map((t, i) => ({t, v: t < 30 ? xs.new : xs.old + i, comp: 1, last: 18 + i * 2, aanv: 27.4 + i * 0.3, doel: 28.2 + (t < 30 ? 3 : 0)}));
        if (xs.state === 'mon_wait') {
          xs.restore_in = Math.max(0, Math.round(600 - since));
          if (since > 130) { xs.state = 'done'; xs.restore = 'niet nodig (Loria overschreef)'; xs.msg = 'Klaar: de Loria heeft de waarde zelf overschreven; niets terug te zetten.'; delete xs.restore_in; }
        }
      }
      return {...xs, write_enabled: write, min: '8131', max: '8300'};
    }
    if (b.pin !== '1234') throw new Error('Onjuiste code.');
    if (b.action === 'check') return {ok: true};
    if (b.action === 'restore') { if (xs.kind >= 0) { xs = {...xs, state: 'done', restore: 'met de hand: OK', msg: 'Teruggezet (met de hand: OK).'}; delete xs.restore_in; return {ok: true}; } throw new Error('Er is geen test om terug te zetten.'); }
    {
      const c = String(b.addr).toUpperCase(), T6 = {'87F275': 0, F275: 0, '87F4B5': 0, F4B5: 0, '87FCD0': 2, FCD0: 2, C6150F: 1, C61504: 0, C4356E: 0};
      if (c in T6) {
        const k = T6[c], ad = c.slice(-4), ar = c.length === 6 ? c.slice(0, 2) : '87', sv = String(b.value).replace(',', '.');
        const x = parseFloat(sv); if (!(x >= 0)) throw new Error('Geef een waarde.');
        const v = k === 2 ? Math.round(x) : (sv.includes('.') || x < 100) ? Math.round(x * 10) : Math.round(x);
        const old = k === 2 ? 0x0137 : k === 1 ? 200 : 282, nv = k === 2 ? (old & 0xFF00) | v : v;
        if (b.action === 'prepare') { xs = {state: 'confirm', area: ar, addr: ad, kind: k, new: nv, old, back: null, echo: '', echo_ok: false, result: '', msg: 'Controleer en bevestig.'}; return {ok: true}; }
        if (b.action === 'confirm') {
          if (!write) throw new Error("Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan.");
          xs = {...xs, state: 'mon_wait', back: nv, echo: '01 42 02 .. .. .. ..', echo_ok: true, result: 'OK', t0: Date.now(), msg: 'Geschreven. Volgen na 1, 5, 15, 30, 60 en 120 s; na 10 min terugzetten als de waarde er nog staat.'};
          L(`Expert-test: ${ar} ${ad} = ${nv}`); return {ok: true};
        }
      }
    }
    if (b.action === 'cancel') { xs.state = 'idle'; return {ok: true}; }
    let a = String(b.addr).toUpperCase().replace(/^0X/, ''), area = '87';
    if (/^C4[0-9A-F]{4}$/.test(a)) { area = 'C4'; a = a.slice(2); }
    const av = parseInt(a, 16);
    if (!/^[0-9A-F]{1,4}$/.test(a)) throw new Error('Adres: 4 hexadecimale tekens, bijv. 8247.');
    if (area === 'C4') {
      if (!['7786', '7779', '7776'].includes(a)) throw new Error('Gebied C4: alleen de klok (7786 uur/minuut, 7779 maand/dag, 7776 jaar).');
      const d = new Date(), sv = String(b.value).trim().toLowerCase();
      const nowV = a === '7786' ? d.getHours() * 256 + d.getMinutes() : a === '7779' ? (d.getMonth() + 1) * 256 + d.getDate() : d.getFullYear();
      const v = sv === 'nu' ? nowV : /^\d+:\d+$/.test(sv) ? sv.split(':')[0] * 256 + +sv.split(':')[1] : parseInt(sv, /^0x/i.test(sv) ? 16 : 10);
      const old = a === '7786' ? nowV - 3 : nowV;
      if (b.action === 'prepare') { xs = {state: 'confirm', kind: -1, area, addr: a, new: v, now: sv === 'nu', old, back: null, echo: '', echo_ok: false, result: '', msg: 'Controleer en bevestig.'}; return {ok: true}; }
      if (b.action === 'confirm') {
        if (!write) throw new Error("Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan.");
        xs = {...xs, state: 'done', back: v, echo: `01 42 02 ${(v >> 8).toString(16).padStart(2, '0')} ${(v & 255).toString(16).padStart(2, '0')} .. ..`, echo_ok: true, result: 'OK', msg: 'Teruggelezen waarde klopt.'};
        L(`Expert: C4 ${a} = ${v}`); return {ok: true};
      }
    }
    if ((av < 0x8131 || av > 0x8300) && !(av >= 0xF94A && av <= 0xFA1F) && av !== 0xF1E8) throw new Error('Adres buiten 8131–8300 (of werkgeheugen: programmablok F94A–FA20 en pauzetimer F1E8): geweigerd.');
    const sv = String(b.value).trim(), v = /^0x/i.test(sv) ? parseInt(sv, 16) : /[a-f]/i.test(sv) ? parseInt(sv, 16) : parseInt(sv, 10);
    if (!(v >= 0 && v <= 65535)) throw new Error('Waarde: 0–65535 decimaal, of hex met 0x (bijv. 0x00C8).');
    const key = av.toString(16).toUpperCase();
    if (b.action === 'prepare') { const old = xMem[key] ?? (av * 31) % 300; xs = {state: 'confirm', kind: -1, area: '87', addr: key, new: v, old, back: null, echo: '', echo_ok: false, result: '', msg: old === v ? 'Gelijk aan de huidige waarde.' : 'Controleer en bevestig.'}; return {ok: true}; }
    if (b.action === 'confirm') {
      if (xs.state !== 'confirm' || xs.addr !== key || xs.new !== v) throw new Error("Eerst 'Lees en vergelijk' voor dit adres en deze waarde.");
      if (xs.old === v && !b.force) throw new Error("De nieuwe waarde is gelijk aan de oude; niet geschreven. Kies 'toch schrijven' voor een test.");
      if (!write) throw new Error("Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan.");
      xMem[key] = v; const h = x => x.toString(16).toUpperCase().padStart(2, '0');
      xs = {...xs, state: 'done', back: v, echo: `01 42 87 ${h(av >> 8)} ${h(av & 255)} ${h(v >> 8)} ${h(v & 255)} .. ..`, echo_ok: true, result: 'OK', msg: 'Teruggelezen waarde klopt.'};
      L(`Expert: 87 ${key} = ${v}`); return {ok: true};
    }
    throw new Error('Onbekende actie.');
  }
  // netvermogen in de demo: overdag teruglevering door zon
  function demoNet() { const h = new Date().getHours() + new Date().getMinutes() / 60; return h > 10 && h < 15 ? -1450 : 320; }
  function demoSlim() {
    const P = [0.24, 0.23, 0.22, 0.22, 0.22, 0.24, 0.28, 0.33, 0.34, 0.30, 0.26, 0.22, 0.20, 0.19, 0.20, 0.23, 0.27, 0.33, 0.37, 0.35, 0.30, 0.27, 0.26, 0.25];
    const h0 = new Date(); h0.setMinutes(0, 0, 0); const H0 = h0.getHours();
    const srt = [...P].sort((a, b) => a - b);
    const plan = [...Array(24).keys()].map(i => { const h = (H0 + i) % 24; return {p: P[h], c: P[h] <= srt[7] ? -1 : P[h] >= srt[16] ? 1 : 0}; });
    return {time_ok: true, hour0: Math.floor(h0 / 1000), net_w: demoNet(), room_min: 20.1, room_max: 21.4, t_avg: 7.6,
      have_prices: true, prices_ahead: 24 + (24 - H0), prices_until: Math.floor(h0 / 1000) + (48 - H0) * 3600, plan,
      today: {heat: 21.4, heat_expensive: 3.1, price_heat: 0.228, price_day: 0.263, pause_expensive_min: 35, starts: 4, pauses: 3, pause_auto_min: 34}};
  }
  function baseState() {
    const p = rec5[rec5.length - 1], t = now(), sup = p.sup + rnd(0.2), ret = p.ret + rnd(0.1), q = p.flow + rnd(0.2), pth = q / 60 * 4.18 * (sup - ret), pel = p.pel * 1000 + rnd(15);
    const td = {ymd: 0, heat_cv: 9.7, heat_sww: 2.2, elec: 3.6, starts: 4, yest_heat: 14.2, yest_elec: 4.3, t_out_avg: 6.4, t_out_min: 3.1, t_out_max: 9.2};
    const copOn = !!cfg.cop_enabled;
    const lkw = Math.max(0, Math.round(pth * 0.97 / 0.036) * 0.036);   // FCD0/FCD4 × 36 W; debiet × ΔT ligt er net boven
    const left = write ? Math.max(0, 900 - Math.floor((Date.now() - writeAt) / 1000)) : 0; if (write && !left) write = false;
    const dt = new Date();
    return {t, online: true, fase: p.fase === 7 ? 'Tapwater verwarmen' : 'Verwarmen', comp: true, sww: p.fase === 7, defrost: false, write, write_left: left, leds,
      alerts: [{id: 'veel_ontdooien', naam: 'Veel ontdooicycli', tekst: '17 keer vandaag, grens 15'}],
      pz: (() => { const r = dPz.until ? Math.max(0, Math.round((dPz.until - Date.now()) / 1000)) : 0; return {active: r > 0, own: r > 0, remain_s: r, why: r > 0 ? 'handmatig' : '', last: 'Run 9 min: uit tot 20 min (pendelrem)', fault: false, count_today: 3, auto_min_today: 34, par36: 4, price_cls: 0, auto: true, price: false, sun: true, mode: cfg.pz_mode || 'lerend', target_min: cfg.pz_min_run || 30, measuring: cfg.pz_mode !== 'vast',
        learn: cfg.pz_mode === 'vast' ? undefined : [{lo: 4, hi: 6, pause_min: 26, run_avg_min: 34, n: 7, fail: 0, off: false, adj: 0, at: Math.floor(Date.now() / 1000) - 7200, now: false},
                {lo: 6, hi: 8, pause_min: 38, run_avg_min: 27, n: 5, fail: 1, off: false, adj: 1, at: Math.floor(Date.now() / 1000) - 1800, now: true},
                {lo: 8, hi: 10, pause_min: 20, run_avg_min: 12, n: 5, fail: 5, off: true, adj: 1, at: Math.floor(Date.now() / 1000) - 86400, now: false}]}; })(),
      v: {aanvoer: sup, retour: ret, tapwater: p.dhw, buiten: p.out, gewenste_aanvoer: p.tgt, debiet: q, aanvoerdoel: p.tgt, fase: p.fase, compressor_stap: 3, compressor_last: p.fase === 7 ? 100 : 58, klepstand: p.fase === 7 ? 2 : 1, element_tapwater: 0, pauze_par36: 0, warmte_cv_kw: p.fase === 7 ? 0 : lkw, warmte_sww_kw: p.fase === 7 ? lkw : 0, koudemiddel: 29.6, buiten_gem: 7.9, modus_cv: dctl.modus_cv, modus_tapwater: dctl.modus_tapwater, kamer_comfort: room, kamer_eco: dctl.kamer_eco, sww_comfort: dctl.sww_comfort, sww_eco: dctl.sww_eco, stooklijn_helling: dctl.stooklijn_helling, stooklijn_verschuiving: dctl.stooklijn_verschuiving, max_aanvoer: dctl.max_aanvoer, ruimtevoeler: 0, pompstand: 4,
        par7: dctl.par7, par8: dctl.par8, par71: dctl.par71, par72: 16, par73: dctl.par73, par79: 0, loria_firmware: 27.33,
        compressorstarts: 18234, bijverwarming: 0, bijverw_hele: 4, bijverw_frac: 50, boost: 0, noodbedrijf: 0, jaar: dt.getFullYear(), maanddag: (dt.getMonth() + 1) * 100 + dt.getDate(), weekdag: (dt.getDay() + 6) % 7 + 1,
        warmte_cv_dag: 9.7, warmte_sww_dag: 2.2, buitenunit: Math.round(p.out), gewenste_kamer: room, gemeten_kamer: null, sww_setpoint: 50, pompsnelheid: 84, klok: (dt.getHours() + 1) % 24 * 100 + dt.getMinutes(), par32: 55},
      d: {delta_t: sup - ret, p_th: lkw, p_th_flow: pth, p_th_src: 'loria', p_el: copOn ? pel : null, cop: copOn ? lkw * 1000 / pel : null,
        cop_est: Math.min(7, Math.max(1, (cfg.cop_est_factor ?? 0.45) * (sup + 276.15) / (sup + 3 - Math.round(p.out) + 6))), cop_est_factor: cfg.cop_est_factor ?? 0.45, starts: 4, defrosts: 7, defrost_min: 38, defrost_src: "vraag_cv", defrost_last_s: 310, runs: 3, run_min_today: 412, run_avg_min: 137.3, run_shortest_min: 9, run_longest_min: 391, run_last_min: 9, run_now_min: 55, load_avg: 58, heater: false, dhw_el: false, heater_kwh: 0.45, boost: false, emergency: false, tot_cv: 6214.3, tot_sww: 1288.6, tot_el: 1902.4},
      cop_on: copOn, el_src: copOn ? 1 : 0,
      scop: demoScop(), fault: 0,
      anom: (() => { const on = cfg.anom_on !== false, lu = Math.floor(Date.now() / 1000) + 5 * 86400 - (dAnom.relearn ? -9 * 86400 : 0);
        return on ? {on, from: lu - 14 * 86400, learn_until: lu, flow: {st: 'leren', ref: 15.4, cur: null, pct: null, d: 4}, eff: {st: 'leren', ref: 0.0376, cur: null, pct: null, d: 5},
          defr: {st: 'ok', ref: 3.6, cur: 4.4, pct: 22, d: 4}} : {on, from: 0, learn_until: 0, flow: {st: 'uit'}, eff: {st: 'uit'}, defr: {st: 'uit'}}; })(),
      today: td, sys: {version: '1.18.20 (demo)', ota: 'goedgekeurd', discovery: true, uptime: 3 * 86400 + 4000, ip: '192.168.1.57', ssid: 'Thuis', rssi: -58, ap: false, mqtt: true, mqtt_on: true, usb: 5.08,
        heap: 212000, psram: 7900000, time_ok: true, days: dayRecs.length, bus: {req: 48211, ok: 48190, timeout: 19, crc: 2, exc: 0, rounds: 2296}},
      watch: watch.map(c => ({code: c, raw: ({'87F4D4': '3C 48', '87FCD0': '00 92', '87FCD4': '00 00', '87FCDC': '84 1D', '87FCDE': '00 34', '87FCE4': '00 00', '87FCE6': '00 00', '87F1E8': '00 00', '87F68C': '20 09', '87F1A2': '03 14', '87F1A4': '00 00'})[c] || '64 00', err: false, exc: 0})), ctl: ctlShort(),
      inputs: {net: 9, prices: 4200, room_min: 140, room_max: 2900, elec: 6, energy: null, elec_w: pel, room_min_v: 19.8, room_max_v: 21.4, ext_control: !!cfg.ext_control}};
  }
  const regsMeta = [['aanvoer', 'Aanvoertemperatuur', 'C4178F', '°C', 'Zeker (Info 3)'], ['retour', 'Retourtemperatuur', 'C417DA', '°C', 'Zeker (Info 5)'], ['tapwater', 'Tapwatertemperatuur', 'C43561', '°C', 'Zeker (Info 11)'],
    ['buiten', 'Buitentemperatuur', 'C66601', '°C', 'Zeker (Info 2)'], ['gewenste_aanvoer', 'Gewenste aanvoertemperatuur', 'C61504', '°C', 'Zeker (Info 4)'], ['debiet', 'Debiet', 'C474B9', 'L/min', 'Zeker (Info 6)'],
    ['fase', 'Bedrijfsfase (code)', 'C40FC2', '', 'Waargenomen'], ['compressor_stap', 'Compressor aan/uit (3 = aan)', 'C430FD', '', 'Sterk'], ['compressorstarts', 'Compressorstarts (teller Loria)', 'C6039B', '', 'Sterk'],
    ['warmte_cv_kw', 'Warmteafgifte CV (Loria)', 'C67229', 'kW', 'Sterk'], ['buiten_gem', 'Buitentemperatuur gemiddeld (ca. 8 uur)', 'C44D25', '°C', 'Sterk'],
    ['warmte_cv_dag', 'Warmte CV vandaag (Loria)', 'C6724F', 'kWh', 'Gecorreleerd'], ['gewenste_kamer', 'Gewenste kamertemperatuur', 'C6150F', '°C', 'Waarschijnlijk'], ['pompsnelheid', 'Circulatiepomp snelheid', 'C41426', '%', 'Getest 6004 (par. 70)'], ['klok', 'Klok Loria', 'C47786', '', 'Zeker (Info 1)']];
  const cfg = {wifi_ssid: 'Thuis', wifi_pass: '********', hostname: 'loribus', ap_pass: '********', mqtt_enabled: true, mqtt_host: '192.168.1.10', mqtt_port: 1883, mqtt_user: 'loribus', mqtt_pass: '********',
    mqtt_prefix: 'loribus', cop_enabled: true, cop_est_factor: 0.45, leg_auto: true, anom_on: true, elec_topic: 'loribus/invoer/elektrisch_vermogen', elec_unit: 'W', energy_topic: '', discovery: true, discovery_prefix: 'homeassistant',
    led_night: true, led_night_from: '23:00', led_night_to: '07:00', al_offline_min: 10, al_dhw_min: 38, al_sup_cv_margin: 5, al_sup_dhw: 65, pz_auto: true, pz_mode: 'lerend', pz_min_run: 30, pz_off: 20, pz_max: 60, pz_day_max: 360, pz_tmin: 2, pz_price: false, pz_price_off: 45, pz_sun: true, pz_sun_w: 800, pz_room_min: 19.5, al_starts_max: 30, al_defrost_max: 15, al_clock_min: 2, bs_enabled: false, bs_follow: true, bs_base: 20, bs_tmild: 7, bs_a: 3.9, bs_b: 0.25, bs_estart: 2, bs_estop: 2, bs_dload: 1.5, bs_spmin: 17, bs_minblock: 60, bs_minpause: 60, bs_maxpause: 300, bs_roommin: 19.5, bs_roommax: 22, bs_spload: 21, bs_sppause: 18, sl_sun: false, sl_price: false, sl_shift: true, sl_sun_on: 1200, sl_sun_off: 200, sl_quiet_from: '23:00', sl_quiet_to: '06:00', loria_addr: 1, poll_s: 15, wr_page_max: 10, wr_rem_min: 15, ext_control: false, season: {on: true, auto: true, manual: 1, t_winter: 5, t_summer: 15, hyst: 1, min_days: 7, p: [{mode: 4, comfort: 20, eco: 19, shift: null, pump: null}, {mode: 4, comfort: 20, eco: 17.5, shift: null, pump: null}, {mode: 0, comfort: null, eco: null, shift: null, pump: null}]}, watch_fmt: WT_FINDS, leds: true, web_user: '', web_pass: '', tz: 'CET-1CEST,M3.5.0,M10.5.0/3', ntp: 'pool.ntp.org', watch};
  const logl = [];
  const L = (m) => { const d = new Date(), l = `${d.toTimeString().slice(0, 8)} I [demo] ${m}`; logl.push(l); onMsg({type: 'logline', line: l}); };
  async function apiF(path, body) {
    await new Promise(r => setTimeout(r, 120));
    if (path === '/api/v1/history/recent') return enc5();
    if (path === '/api/v1/slim') return demoSlim();
    if (path === '/api/v1/expert') return demoExpert(body);
    if (path === '/api/v1/history/days') return encDays();
    if (path.startsWith('/api/v1/watchtrend')) return demoWt(+(path.split('h=')[1] || 4));
    if (path === '/api/v1/ctl') return demoCtl(body);
    if (path === '/api/v1/writes') return {ymd: 20261129, total: 2, page_max: 24, rem_min: 15, pages: [{range: '8240–825F', n: 2}]};
    if (path === '/api/v1/anomaly') { dAnom.relearn = true; L('Opnieuw leren gestart (14 dagen)'); return {ok: true}; }
    if (path === '/api/v1/config') { if (body) { const sz = body.season ? {...cfg.season, ...body.season} : cfg.season; Object.assign(cfg, body); cfg.season = sz; if (body.watch) watch = body.watch; L('Instellingen opgeslagen'); return {ok: true}; } return {...cfg}; }
    if (path === '/api/v1/registers') { const s = state(); return regsMeta.map(([k, n, c, u, z]) => ({key: k, naam: n, code: c, unit: u, zeker: z, v: s.v[k], raw: s.v[k] == null ? '' : (Math.round(s.v[k] * (u === '°C' || u === 'L/min' || u === 'kWh' ? 10 : 1)) & 0xffff).toString(16).toUpperCase().padStart(4, '0').replace(/(..)(..)/, '$1 $2'), age: Math.floor(Math.random() * 14), ok: 2290, fail: 1})); }
    if (path === '/api/v1/leds') { leds = body.on; L(`LED's ${leds ? 'aan' : 'uit'}`); return {ok: true}; }
    if (path === '/api/v1/write') { write = body.enabled; writeAt = Date.now(); L('Schrijven ' + (write ? 'TOEGESTAAN' : 'uit')); onMsg(state()); return {ok: true}; }
    if (path === '/api/v1/setpoint') { if (!write) throw new Error("Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan."); if (!(body.value >= 18 && body.value <= 22)) throw new Error('Kamersetpoint moet tussen 18 en 22 °C liggen.');
      L(`Kamersetpoint ${body.value} °C naar de Loria`); setTimeout(() => { room = body.value; onMsg(state()); }, 3000); return {ok: true}; }
    if (path === '/api/v1/wifiscan') return {nets: [{ssid: 'Thuis', rssi: -58}, {ssid: 'Thuis-gast', rssi: -61}, {ssid: 'Ziggo1234', rssi: -80}]};
    if (path === '/api/v1/restart') { L('Herstart (demo: gebeurt niet echt)'); return {ok: true}; }
    return {};
  }
  // bediening: standen, setpoints, weekprogramma's (zoals op 28/29 nov gelezen)
  const dPz = {until: 0};
  const dctl = {modus_cv: 4, modus_tapwater: 4, kamer_eco: 17.5, sww_comfort: 55, sww_eco: 40, stooklijn_helling: 0.6, stooklijn_verschuiving: -0.1, max_aanvoer: 45, par7: 1, par8: 1, par71: 1, par73: 0, job: {state: 'idle', key: '', result: '', msg: '', ago: -1}, heat: {active: false, phase: 0, prev: 'PROG'}};
  const progCv = [4, 88, 100, 100, 100, 100], progSww = [38, 78, 100, 100, 100, 100];
  let pCv = [].concat(...Array(7).fill(progCv)), pSww = [].concat(...Array(7).fill(progSww)), pLead = 0, pJob = {state: 'idle', done: 0, total: 0, msg: '', ago: -1}, pWant = {cv: null, sww: null};
  const eCv = pCv.slice(), eSww = [].concat(...Array(7).fill([38, 74, 100, 100, 100, 100]));
  function demoNow() { const n = new Date(); return {dow: (n.getDay() + 6) % 7, min: n.getHours() * 60 + n.getMinutes()}; }
  function demoTxt(sww) {
    const m = sww ? dctl.modus_tapwater : dctl.modus_cv, c = sww ? `comfort ${dctl.sww_comfort} °C` : 'comfort', e = sww ? `eco ${dctl.sww_eco} °C` : 'eco';
    if (m !== 4) return m === 0 ? 'Uit' : m === 2 ? `Eco (vast) · ${e}` : `Comfort (vast) · ${c}`;
    if (!sww) return 'PROG · comfort (hele week)';
    const q = Math.floor(demoNow().min / 15);
    return q >= 38 && q < 74 ? `PROG · ${c} tot 18:30, daarna ${e}` : `PROG · ${e} tot ${q < 38 ? '' : 'morgen '}09:30, daarna ${c}`;
  }
  function ctlShort() { const n = new Date(), f = x => String(x).padStart(2, '0'), ts = d => `${f(d.getDate())}-${f(d.getMonth() + 1)}-${d.getFullYear()} ${f(d.getHours())}:${f(d.getMinutes())}`;
    return {clock: {loria: ts(new Date(n.getTime() + 61 * 60000)), net: ts(n), diff_min: 61, limit_min: 2}, cv: {mode: dctl.modus_cv, txt: demoTxt(false)}, sww: {mode: dctl.modus_tapwater, txt: demoTxt(true)}, heat_now: dctl.heat, leg: {auto: cfg.leg_auto !== false, state: 'wacht'}, job: dctl.job,
    }; }
  function demoCtl(body) {
    if (body) {
      if (body.action === 'refresh' || body.action === 'season_apply') return {ok: true};
      if (body.action === 'pause_learn_reset') { L('Geleerde pauzes gewist'); return {ok: true}; }
      if (body.action === 'pause') { dPz.until = body.value > 0 ? Date.now() + body.value * 1000 : 0; L(body.value > 0 ? 'Pauze verwarming ' + Math.round(body.value / 60) + ' min (handmatig)' : 'Pauze gestopt'); return {ok: true}; }
      if (body.action === 'heat_now') { dctl.heat = {active: true, phase: 1, prev: 'PROG'}; dctl.modus_tapwater = 3; L('Nu opwarmen: tapwater op comfort'); return {ok: true}; }
      if (body.action === 'prog_lead') { pLead = body.lead; if (pLead) { pWant.cv = pWant.cv || pCv.slice(); pWant.sww = pWant.sww || pSww.slice(); } else pWant = {cv: null, sww: null}; L('Weekprogramma\'s: ' + (pLead ? 'Loribus' : 'display') + ' leidend'); return {ok: true}; }
      if (body.action === 'prog_write') {
        if (!write) throw new Error("Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan.");
        const cur = body.blk === 'sww' ? pSww : pCv; let n = 0;
        for (let i = 0; i < 42; i += 2) if (cur[i] !== body.days[i] || cur[i + 1] !== body.days[i + 1]) n++;
        if (body.blk === 'sww') pSww = body.days.slice(); else pCv = body.days.slice();
        if (pLead) pWant[body.blk] = body.days.slice();
        pJob = {state: 'done', blk: body.blk, done: n, total: n, msg: `${body.blk === 'sww' ? 'Tapwater' : 'Verwarming'}: ${n} woord(en) geschreven, teruggelezen OK ✓`, ago: 0};
        L(`Weekprogramma ${body.blk}: ${n} woord(en) naar het werkgeheugen`); return {ok: true};
      }
      if (body.action === 'heat_stop') { dctl.heat = {active: false, phase: 0, prev: 'PROG'}; dctl.modus_tapwater = 4; return {ok: true}; }
      if (!write) throw new Error("Schrijven staat uit. Zet eerst 'Schrijven naar Loria toestaan' aan.");
      const old = body.key === 'kamer' ? room : dctl[body.key];
      if (body.key === 'kamer') room = body.value; else dctl[body.key] = body.value;
      dctl.job = {state: 'done', key: body.key, result: old === body.value ? 'GELIJK' : 'OK', msg: `${body.key}: ${old} → ${body.value}, teruggelezen ✓`, ago: 0};
      L(`Bediening: ${body.key} = ${body.value}`); onMsg(state()); return {ok: true};
    }
    const same = (a, b) => a.every((x, i) => x === b[i]);
    return {...ctlShort(), prog: {at: Math.floor(Date.now() / 1000) - 300, busy: false, order: 'ma-zo', cv: pCv, sww: pSww, cv_copy: pCv, cv_eep: eCv, sww_eep: eSww, lead: pLead,
      want_cv: pWant.cv ? {has: true, days: pWant.cv, same: same(pWant.cv, pCv), rewrites: 0, fight: false} : {has: false, rewrites: 0, fight: false},
      want_sww: pWant.sww ? {has: true, days: pWant.sww, same: same(pWant.sww, pSww), rewrites: 0, fight: false} : {has: false, rewrites: 0, fight: false},
      cv_display_diff: !same(pCv, eCv), sww_display_diff: !same(pSww, eSww), cv_copy_diff: false, dagkeuze_cv: 10, dagkeuze_sww: 10, job: pJob, ...demoNow()}, limits: {},
      writes: {total: 1, page_max: 10, rem_min: 15, pages: [{range: '8240–825F', n: 1}], life: {total: 14, since: Math.floor(Date.now() / 1000) - 3 * 86400, year: 2026, year_count: 14, prev_year_count: 0, budget_cycles: 50000, year_budget: 2500}}};
  }
  // volglijst-trend: compressor %, vraag en energietellers zoals op 29 nov gemeten
  function demoWt(h) {
    const codes = Object.keys(WT_FINDS), n = h * 60, now = Math.floor(Date.now() / 60000) * 60, buf = new ArrayBuffer(268 + n * 72), dv = new DataView(buf);
    dv.setUint32(0, 0x4C425754, true); dv.setUint32(8, n, true);
    codes.forEach((c, k) => { dv.setUint32(12 + 4 * k, parseInt(c, 16), true); dv.setUint32(140 + 4 * k, 0, true); });
    let ecv = 3365234, esww = 0;
    for (let i = 0; i < n; i++) {
      const t = now - (n - 1 - i) * 60, o = 268 + i * 72, hr = new Date(t * 1000).getHours() + new Date(t * 1000).getMinutes() / 60;
      const sww = hr % 24 >= 9.3 && hr % 24 < 9.7, run = sww || Math.sin(hr * 1.7) > -0.6, pct = !run ? 0 : sww ? Math.round(100 - (hr % 24 - 9.3) * 150) : Math.round(45 + 40 * Math.sin(hr * 0.9));
      const kw = !run ? 0.1 : 6.5 * pct / 100;
      if (sww) esww += Math.round(kw * 60 / 0.036); else ecv += Math.round(kw * 60 / 0.036);
      const v = {'87F4D4': pct << 8 | 72, '87FCD0': sww ? 0 : Math.round(pct * 1.9), '87FCD4': sww ? Math.round(pct * 0.95) : 0, '87FCDC': ecv & 0xffff, '87FCDE': ecv >>> 16,
        '87FCE4': esww & 0xffff, '87FCE6': esww >>> 16, '87F1E8': 0, '87F68C': (sww ? 0x50 : 0x20) << 8 | 9, '87F1A2': 0, '87F1A4': 0};
      dv.setUint32(o, t, true); dv.setUint32(o + 4, (1 << codes.length) - 1, true);
      codes.forEach((c, k) => dv.setUint16(o + 8 + 2 * k, v[c], true));
    }
    return buf;
  }
  function start() {
    build();
    ['Loribus 1.18.20 start (reset-reden 1)', 'Verbonden met \'Thuis\', IP 192.168.1.57, signaal -58 dBm', 'Bereikbaar op http://loribus.local', 'Verbonden met 192.168.1.10:1883', 'Loria online'].forEach(m => logl.push('18:02:1' + logl.length + ' I [demo] ' + m));
    onMsg({type: 'log', lines: logl.join('\n')});
    onMsg(state());
    setInterval(() => onMsg(state()), 3000);
    window.loribusDemoSet = o => { override = o; onMsg(state()); };
  }
  return {api: apiF, start};
})();

/* ================================================================ start */
if (DEMO) { document.querySelectorAll('a[href^="/api/"]').forEach(a => a.addEventListener('click', e => { e.preventDefault(); banner(T('In de demo zijn er geen bestanden om te downloaden.')); })); }
/* ---------------------------------------------------------------- vaste teksten van de pagina vertalen */
const staticNodes = [], staticAttrs = [];
(function collect() {
  const w = document.createTreeWalker(document.body, NodeFilter.SHOW_TEXT, {acceptNode: n =>
    (!n.parentElement || n.parentElement.closest('script,style,pre,#log')) ? NodeFilter.FILTER_REJECT :
    (n.nodeValue.trim() && /[A-Za-zÀ-ÿ]/.test(n.nodeValue) ? NodeFilter.FILTER_ACCEPT : NodeFilter.FILTER_REJECT)});
  for (let n; (n = w.nextNode());) staticNodes.push([n, n.nodeValue]);
  document.querySelectorAll('[placeholder],[aria-label],[title]').forEach(el => ['placeholder', 'aria-label', 'title'].forEach(a => {
    if (el.hasAttribute(a)) staticAttrs.push([el, a, el.getAttribute(a)]); }));
})();
function applyLang() {
  LOC = LANG === 'en' ? 'en-GB' : 'nl-NL';
  MONTHS = LANG === 'en' ? MONTHS_EN : MONTHS_NL;
  document.documentElement.lang = LANG;
  for (const [n, nl] of staticNodes) {
    const t = nl.trim(), lead = nl.slice(0, nl.indexOf(t)), tail = nl.slice(nl.indexOf(t) + t.length);
    n.nodeValue = LANG === 'en' && EN[t] !== undefined ? lead + EN[t] + tail : nl;
  }
  for (const [el, a, nl] of staticAttrs) el.setAttribute(a, LANG === 'en' && EN[nl] !== undefined ? EN[nl] : nl);
  document.querySelectorAll('#langSeg button').forEach(b => b.setAttribute('aria-pressed', String(b.dataset.lang === LANG)));
}
document.querySelectorAll('#langSeg button').forEach(b => b.onclick = () => {
  LANG = b.dataset.lang;
  try { localStorage.setItem('loribus_lang', LANG); } catch (_) {}
  applyLang();
  if (S) render();
  route();
  if (LANG === 'en' && !LOGEN) loadLogEn(); else showLog();
});
applyLang();
/* ---------------------------------------------------------------- licht / donker (leeg = volg apparaat) */
let THEME = document.documentElement.dataset.theme || '';
function applyTheme() {
  if (THEME) document.documentElement.dataset.theme = THEME; else delete document.documentElement.dataset.theme;
  try { THEME ? localStorage.setItem('loribus_theme', THEME) : localStorage.removeItem('loribus_theme'); } catch (_) {}
  document.querySelectorAll('#themeSeg button').forEach(b => b.setAttribute('aria-pressed', String(b.dataset.theme === THEME)));
  const dark = THEME ? THEME === 'dark' : matchMedia('(prefers-color-scheme: dark)').matches;
  document.querySelector('meta[name="theme-color"]')?.setAttribute('content', dark ? '#0e1513' : '#0c7c74');
  Object.keys(charts).forEach(redraw);
}
document.querySelectorAll('#themeSeg button').forEach(b => b.onclick = () => { THEME = THEME === b.dataset.theme ? '' : b.dataset.theme; applyTheme(); });
applyTheme();
/* ---------------------------------------------------------------- installeerbaar als app (alleen via https of localhost) */
if (!DEMO && 'serviceWorker' in navigator && window.isSecureContext) navigator.serviceWorker.register('sw.js').catch(() => {});

connect();
loadFaults();
loadLogEn();
loadRecent();
loadDays();
loadCfg();
route();
})();
