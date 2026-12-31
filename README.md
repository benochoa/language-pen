# language-pen

A handheld pen that photographs one printed word, reads it, and shows the translation on a small e-paper screen. It runs on an ESP32-S3, and the firmware is written in C on ESP-IDF.

**Status:** in progress. The camera and the screen each work on real hardware. Reading and translating the word is not built yet.

## How it will work

1. Point the pen at a word and press a button.
2. The camera takes a grayscale picture.
3. The image pipeline separates ink from paper, finds the words, and picks the one being pointed at.
4. The pen reads the letters and looks up the translation.
5. The translation appears on the screen, and the word is saved to a microSD card as a file Anki can import.

## Progress

| Part | Status |
|---|---|
| Camera: 320x240 grayscale frames | Working |
| Sending frames to a laptop as PGM and PNG | Working |
| E-paper driver: SPI, init, full refresh, frame buffer | Working |
| Drawing text on the screen | Next |
| Image pipeline | Build system only |
| Button, LED flash, SD card, Anki export | Planned |
| Translation | Planned |

In early tests, the camera produced legible photos of a printed French book, both of a full page and of a few words close up.

## Hardware

| Part | Notes |
|---|---|
| Freenove ESP32-S3-WROOM CAM (N8R8) | 8 MB flash, 8 MB octal PSRAM, onboard microSD slot |
| GC0308 camera | Came with the board. 640x480 maximum, no JPEG output |
| LAFVIN 2.13" e-paper HAT | 250x122, black and white, driven with the SSD1680 command set. Interface switch (BS) set to 0 for 4-wire SPI |
| White LEDs, 2N2222 transistor, buttons, resistors | For the flash and controls, not wired yet |

### Wiring

The camera plugs into the board's own connector. The e-paper connects with its 8-pin cable:

| E-paper | ESP32-S3 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| DIN | GPIO21 |
| CLK | GPIO14 |
| CS | GPIO47 |
| DC | GPIO2 |
| RST | GPIO41 |
| BUSY | GPIO42 |

All pin numbers, including the camera's, are in [`firmware/main/board_pins.h`](firmware/main/board_pins.h).

## Repo layout

```
firmware/       ESP-IDF project for the pen
  main/         app_main, camera setup, e-paper driver, pin map
src/pipeline/   image pipeline in portable C, with no ESP-IDF code
src/host/       laptop program that runs the pipeline
tools/          Python scripts for capturing and converting frames
Makefile        laptop build
```

The pipeline is kept separate from the firmware so the same code can be tested on a laptop and later run on the pen.

