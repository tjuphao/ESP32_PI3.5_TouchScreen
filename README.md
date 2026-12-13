# ESP32 with a PiTFT 3.5" touchscreen

A PlatformIO project for using a PiTFT 3.5" touchscreen, made for the Raspberry Pi, with an Ayarafun Node32s (ESP32) board.

**Status:** the application shows "Hello World" in the center of the display. The touchscreen is not used yet.

<img src="documents/esp32_pitft35_hello_world.jpg" width="800" alt="Node32s on a breadboard, connected to the PiTFT 3.5-inch display, which shows Hello World">

## Hardware

- Ayarafun Node32s (ESP32) board
- PiTFT 3.5" touchscreen (HX8357D display driver, 320x480) with a 2x13 Raspberry Pi header
- Jumper wires
- USB cable for power and uploads

## Wiring

The display and the touch controller share one SPI bus. Each has its own chip select pin.

| PiTFT header pin | PiTFT signal | Node32s pin | Label on Node32s |
|------------------|--------------|-------------|------------------|
| 1 | 3.3V (logic and touch) | 3V3 | 3V3 |
| 2 (or 4) | 5V (backlight boost) | 5V / VIN | 5V (or VIN) |
| 6 (or 9, 14, 20, 25) | GND | GND | GND |
| 19 | MOSI (shared SPI) | GPIO 23 | IO23 / MOSI |
| 21 | MISO (shared SPI) | GPIO 19 | IO19 / MISO |
| 23 | SCLK (shared SPI) | GPIO 18 | IO18 / SCK |
| 24 | TFT_CS (display chip select) | GPIO 17 | IO17 / TX2 |
| 22 | TFT_DC (display data/command) | GPIO 16 | IO16 / RX2 |
| 26 | RT_CS (touch chip select) | GPIO 21 | IO21 / SDA |

Disconnect the power while wiring. Do not swap the 3.3V and 5V wires: the ESP32 and the PiTFT logic work at 3.3V.

The same pins are set in [src/main/main_const.h](src/main/main_const.h).

### Header pin numbers

The pins are numbered in pairs, as on the Raspberry Pi: odd numbers in one row and even numbers in the other. Find pin 1 on the board before connecting anything, because the rows appear mirrored when the board is turned over.

```
 3.3V    1 ●  ● 2    5V
         3 ○  ● 4    5V (alternative)
         5 ○  ● 6    GND
         7 ○  ○ 8
  GND    9 ●  ○ 10
        11 ○  ○ 12
        13 ○  ● 14   GND
        15 ○  ○ 16
        17 ○  ○ 18
 MOSI   19 ●  ● 20   GND
 MISO   21 ●  ● 22   TFT_DC
 SCLK   23 ●  ● 24   TFT_CS
  GND   25 ●  ● 26   RT_CS
```

● pins are in the wiring table, ○ pins are not used. One 5V pin and one GND pin are enough.

### Wiring diagram

![Wiring diagram: each PiTFT header pin from the wiring table connected to its Node32s pin](documents/wiring_diagram.svg)

The 5V, 3.3V and GND wires have the same colors as in the photo above. Find the pins on the Node32s by their printed labels.

### Why these pins

- GPIO 18, 19 and 23 are the ESP32's default VSPI pins, so the standard Arduino `SPI` object works without changes.
- GPIO 16, 17 and 21 are general-purpose pins. They avoid the boot strapping pins (GPIO 0, 2, 5, 12 and 15), which can stop the board from starting if something pulls them to the wrong level.
- GPIO 21 is also the default I2C data pin (SDA). To add an I2C device, choose another data pin in `Wire.begin()`.

## Getting started

You need [PlatformIO](https://platformio.org/), either as the VS Code extension or the command line tool.

Download or clone this repository, connect the board over USB and run:

```sh
pio run -t upload
```

This builds the `node32s` environment from [platformio.ini](platformio.ini) and uploads it. If the upload cannot connect, hold the BOOT button while it starts. The required libraries are downloaded on the first build.

The display then shows "Hello World" in white on black. To change the text, its size or the screen rotation, edit [src/main/main_const.h](src/main/main_const.h).

## Troubleshooting

- **Dark screen:** check the 5V and GND wires. The backlight runs on 5V.
- **Backlight on, but no text:** check the 3.3V, TFT_CS, TFT_DC, MOSI and SCLK wires, and that the display uses the HX8357D driver.
- **Upside-down picture:** change `TFT_ROTATION` from 1 to 3 in [src/main/main_const.h](src/main/main_const.h).
- **Distorted picture:** use shorter wires or lower `TFT_SPI_SPEED_HZ` in [src/main/main_const.h](src/main/main_const.h).
