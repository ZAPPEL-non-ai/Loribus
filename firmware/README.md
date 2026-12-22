# Loribus firmware

## Just want to flash?

Download the images from [`bin/`](bin/) (or from [Releases](../../../releases)):

| File | Use |
|---|---|
| `loribus_<version>_volledig.bin` | First flash over USB at address `0x0` (bootloader, partition table and app in one image) |
| `loribus_<version>_update.bin` | Update through the web page: **System → Update firmware**. Settings and history are kept. |

Step-by-step instructions: [Getting started](../README.md#getting-started).

SHA-256 of 1.18.20:

```
0c2bd5a024922af97b3e2b141efe2af0d6d20ff9528c744bba213142872456d6  loribus_1.18.20_volledig.bin
f19ee9715baae2f85b201d6e1929aecd1d0ba117e6e6ef0b5e0ae41e4fbe89a3  loribus_1.18.20_update.bin
```

## Folder layout

| Path | Contents |
|---|---|
| `bin/` | Released firmware images |
| `src/` | ESP32-S3 source (C++, Arduino framework) |
| `web/` | Web interface (HTML, JavaScript, icons, fault-code table, English log templates) |
| `tools/embed_web.py` | Build step that packs `web/` into the firmware (`src/web_assets.h`, `src/storingen_gen.h`) |
| `platformio.ini` | Build settings (board, libraries, flags) |
| `partitions_16MB.csv` | Flash layout for the 16 MB module (two OTA slots + LittleFS) |

## Building

1. Install VS Code with the PlatformIO extension.
2. Open this `firmware/` folder.
3. **Build** → the app image is `.pio/build/loribus/firmware.bin` (same as `_update.bin`).
4. **Upload** flashes over USB, or upload `firmware.bin` through **System → Update firmware**.

The generated headers are rebuilt on every build and are not in git.
