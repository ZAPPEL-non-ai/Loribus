# Loribus hardware

Board revision: **V1.0 (11-2026)**.

![Loribus V1.0 board](../docs/images/pcb.jpg)

Hardware license: [CERN-OHL-S-2.0](LICENSE).

## Files

| Folder | Contents |
|---|---|
| [`pcb/gerbers/`](pcb/gerbers/) | Gerbers and drill file (KiCad 10). 2 layers, 83 × 50 mm, 1.6 mm. Zip the folder and upload it to JLCPCB or another fab; the ready-made zip is attached to each [release](../../../releases). |
| [`case/`](case/) | 3D-printable case: `Loribus_case_bottom_V24c.stl` (89 × 56 × 23 mm) and the snap-fit lid `Loribus_case_lid_V24c.stl` (86 × 53 × 14 mm). |

![3D-printed case, closed and exploded](../docs/images/case.png)

![Board fitted in the case](../docs/images/case-pcb.png)

### Printing the case

| Part | Orientation | Supports |
|---|---|---|
| `Loribus_case_bottom_V24c.stl` | As-is: floor on the bed, opening up | None; the USB-C and Molex openings in the walls bridge fine |
| `Loribus_case_lid_V24c.stl` | Upside down: flat top face (with the LORIBUS text) on the bed, pegs and snap hooks pointing up | None |

Suggested slicer settings (any FDM printer, 0.4 mm nozzle):

- Layer height 0.2 mm (0.16 mm for crisper lid text)
- 3 walls / perimeters, 4 top and bottom layers, 15–20 % infill
- Material: PLA is fine indoors; PETG if the case sits in a warm spot, e.g. close to the hydraulic module
- A brim is usually not needed; use one if your printer tends to lift corners
- Two colours work well: change filament for the last layers of the lid to make the text stand out, or print the lid and bottom in different colours

Both parts are single closed bodies (checked: watertight, no loose shells). The case was designed in the same coordinates as the PCB, so you don't need to move anything in your slicer except putting the lid upside down.

### Assembly

1. Check that the snap hooks on the lid are clean; remove any stringing.
2. Lay the board on the four standoffs in the bottom, with the USB-C and Molex connectors towards the openings in the long wall.
3. Press the lid on until the hooks click. The pegs of the lid hold the board down on the standoffs, so no screws are needed.
4. RST and BOOT can be reached through the two small holes in the lid (use a paperclip); the three windows show the LEDs.
5. To mount on a wall: two screws through the keyhole slots in the bottom (before putting the board in), then hang the case on them.

To open: carefully lever the lid at a snap hook with a flat screwdriver.

## Main parts

| Part | Notes |
|---|---|
| ESP32-S3-WROOM-1-N16R8 | 16 MB QIO flash, 8 MB octal PSRAM |
| RS485 transceiver | half duplex, driver enable on GPIO 21 (high = transmit) |
| USB-C | 5 V power and flashing (native USB, CDC) |
| LEDs | green = power, blue = read round, red = fault |
| Buttons | BOOT (GPIO 0) and RST |
| VBUS sense | divider 220 k / 47 k to GPIO 2 |

## ESP32-S3 pin-out

| GPIO | Function |
|---|---|
| 47 | RS485 TX |
| 18 | RS485 RX |
| 21 | RS485 DE (high = transmit) |
| 40 | LED blue |
| 41 | LED red |
| 2 | VBUS sense (220 k / 47 k divider) |
| 0 | BOOT button |

## Connecting to the Loria Duo

The hydraulic module has a Molex 2×3 service connector below the expansion vessel.

| Molex pin | Signal | Loribus |
|---|---|---|
| 3 | RS485 A | A |
| 6 | RS485 B | B |
| 4 | GND | GND |
| 1 | 24 V | **not connected** |

Bus settings: 19200 baud, 8N1, Loria address 1. Only one master may be on the bus.

## LEDs and buttons

| | |
|---|---|
| Green | power |
| Blue | lights for 1 s at the start of each read round (only when the Loria answers) |
| Red | blinks once per second: no Wi-Fi, no MQTT (when enabled) or Loria offline |
| BOOT short | LEDs on/off |
| BOOT 3 s | restart |
| BOOT 10 s | factory settings (Wi-Fi/MQTT erased, history kept) |
| RST | hard reset |

A night mode (Settings → LEDs) switches all LEDs off between two times.
