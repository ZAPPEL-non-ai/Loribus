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

### Printing the case

- Print the lid upside down (flat top face on the bed); the bottom prints as-is.
- Both parts are single closed bodies.
- The bottom has two keyhole slots for wall mounting.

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
