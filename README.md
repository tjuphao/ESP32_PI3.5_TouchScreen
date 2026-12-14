# ESP32 with a PiTFT 3.5" touchscreen

A PlatformIO project for using a PiTFT 3.5" touchscreen, made for the Raspberry Pi, with an Ayarafun Node32s (ESP32) board.

**Status:** the application has three pages, made with [LVGL](https://lvgl.io/) 9.4. The buttons at the bottom change the page.

- **Dashboard:** time and date, WiFi status, network name (SSID), signal strength (RSSI) and IP address, and the room temperature, humidity and light level.
- **World clock:** time, date and part of the day in Pittsburgh (local time), Madrid, Bangalore, Bangkok and Melbourne, with daylight saving time. A rising sun, full sun, setting sun or moon shows morning, afternoon, evening or night.
- **Chip info:** software version, chip model and revision, CPU cores and frequency, flash size, speed and use, PSRAM, free and lowest free heap, MAC address, SDK version and uptime. The "Touch test" button opens a [touch test](#touch-test).

<img src="documents/dashboard_page.jpg" width="800" alt="Dashboard page: time and date, WiFi status with signal strength, and cards for temperature, humidity and light">

<img src="documents/chip_info_page.jpg" width="800" alt="Chip info page: firmware version, chip, CPU, flash, PSRAM, heap, MAC address, SDK version and uptime, with a Touch test button">

The network name and parts of the IP and MAC addresses are hidden in the photos. The photos were taken before the world clock page and the seconds were added.

## Hardware

- Ayarafun Node32s (ESP32) board
- PiTFT 3.5" touchscreen (HX8357D display driver, 320x480) with a 2x13 Raspberry Pi header
- HTU21D temperature and humidity sensor (SparkFun)
- BH1750 light sensor
- Jumper wires
- USB cable for power and uploads

<img src="documents/esp32_pitft35_hello_world.jpg" width="800" alt="Node32s on a breadboard, connected to the PiTFT 3.5-inch display, which shows Hello World">

The photo shows the display wiring, before the sensors were added, with an earlier version of the application that displayed "Hello World".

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

### Sensors

The two sensors share one I2C bus, so each signal goes from one Node32s pin to both sensors.

| Signal | HTU21D pin | BH1750 pin | Node32s pin | Label on Node32s |
|--------|------------|------------|-------------|------------------|
| 3.3V | VCC | VCC | 3V3 | 3V3 |
| GND | GND | GND | GND | GND |
| I2C data | SDA | SDA | GPIO 27 | IO27 |
| I2C clock | SCL | SCL | GPIO 22 | IO22 / SCL |
| I2C address | - | ADDR | GND, or not connected | GND |

![Wiring diagram: the 3.3V, GND, SDA and SCL pins of the HTU21D and BH1750 connected to the 3V3, GND, IO27 and IO22 pins of the Node32s](documents/sensor_wiring_diagram.svg)

- The 3V3 and GND pins are shared with the PiTFT. Use the power rails of a breadboard to connect everything.
- Connect the sensors to 3.3V, not 5V.
- GPIO 22 on the Node32s is not the same as pin 22 on the PiTFT header, which is TFT_DC.
- The I2C addresses are 0x40 for the HTU21D and 0x23 for the BH1750. With ADDR on 3V3 the BH1750 uses 0x5C, which also works.
- SDA and SCL need pull-up resistors to 3.3V. Most sensor boards have them. Bare sensor chips need about 4.7 kΩ on each line.

The sensors are read every two seconds in the background, and the values are also sent to the serial port.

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

### Display wiring diagram

![Wiring diagram: each PiTFT header pin from the wiring table connected to its Node32s pin](documents/wiring_diagram.svg)

The 5V, 3.3V and GND wires have the same colors as in the photo above. Find the pins on the Node32s by their printed labels.

### Why these pins

- GPIO 18, 19 and 23 are the ESP32's default VSPI pins, so the standard Arduino `SPI` object works without changes.
- GPIO 16, 17 and 21 are general-purpose pins. They avoid the boot strapping pins (GPIO 0, 2, 5, 12 and 15), which can stop the board from starting if something pulls them to the wrong level.
- GPIO 21 is also the default I2C data pin (SDA). Because the touch controller uses it, the sensors use GPIO 27 for SDA.

## Getting started

You need [PlatformIO](https://platformio.org/), either as the VS Code extension or the command line tool.

Download or clone this repository, set up the WiFi credentials (see below), connect the board over USB and run:

```sh
pio run -t upload
```

This builds the `node32s` environment from [platformio.ini](platformio.ini) and uploads it. If the upload cannot connect, hold the BOOT button while it starts. The required libraries are downloaded on the first build.

The display then shows the dashboard. The chip information is also sent to the serial port at 115200 baud. The screen layout is made for landscape (480x320).

### Code structure

| Folder | Content |
|--------|---------|
| [src/main/](src/main/) | Startup, main loop, pins and settings |
| [src/display/](src/display/) | Connects LVGL to the display and the touchscreen |
| [src/gui/](src/gui/) | The pages and the timers that update them |
| [src/sensor/](src/sensor/), [src/wifi/](src/wifi/) | Sensors, WiFi and clock, which run in the background so they do not stop the display |
| [src/clock/](src/clock/) | Time zones and daylight saving time of the world clock |
| [src/system/](src/system/) | Chip information and software version |
| [src/touch/](src/touch/) | Touchscreen, calibration and touch test |
| [include/lv_conf.h](include/lv_conf.h) | LVGL settings, such as fonts and widgets |

### Software version

The version is `year.month.day.X.Y`, for example `2026.12.13.0.1`. X starts at 0 and Y starts at 1. Set it in [src/system/version.h](src/system/version.h) for each release.

### WiFi credentials

Copy [src/wifi/wifi_credentials.example.h](src/wifi/wifi_credentials.example.h) to `src/wifi/wifi_credentials.h` and enter your network name and password in the copy. The build stops with an error if this file is missing.

`wifi_credentials.h` is listed in [.gitignore](.gitignore), so git does not commit it. Do not enter real credentials in the example file. The compiled firmware also contains the credentials, so do not share it.

The board connects in the background at startup and prints the result and its IP address on the serial port. If the connection fails or is lost, it tries again. The signal icon has one to four bars, and is crossed out when there is no connection. The ESP32 supports 2.4 GHz networks only.

### Date and time

Once connected, the board gets the time from the internet (NTP). This needs internet access and outgoing UDP port 123. Until the time is known, the pages show "--:--:--".

The time zone is US Eastern. To change it, edit `TIME_ZONE`, `LOCAL_CITY` and `LOCAL_COUNTRY` in [src/main/main_const.h](src/main/main_const.h).

The other cities and their daylight saving rules are in [src/clock/world_clock.cpp](src/clock/world_clock.cpp). Morning starts at 5:00, afternoon at 12:00, evening at 17:00 and night at 21:00. These hours are set in the same file.

## Touch test

Press "Touch test" on the "Chip info" page. The test draws a dot where you touch and shows the screen position and the raw controller values. The "Clear" button erases the drawing and "Exit" returns to the pages. The values are also sent to the serial port.

<img src="documents/touch_test_screen.jpg" width="800" alt="Touch test on the display: screen position and raw values at the top left, Cal, Clear and Exit buttons at the top right, and a yellow dot at the touched position">

### Calibration

If the dots are not under your finger, calibrate the touchscreen:

1. Press "Cal" in the touch test, or the BOOT button on the Node32s after startup.
2. Touch and hold the center of each yellow cross until it turns green, then let go. There are five. A stylus is more accurate than a finger.
3. The display shows "Calibration saved" and returns to the touch test.

The calibration is stored on the board and is kept after a restart or a normal firmware upload. If a cross was missed, the display shows "Not accurate, try again" and the old calibration is kept. It is cancelled when a cross is not touched for 30 seconds.

## Troubleshooting

- **Touching does nothing:** press the BOOT button to calibrate. If the crosshairs do not appear, check the RT_CS, MISO, MOSI and SCLK wires, and that the display has an STMPE610 touch controller.
- **Temperature, humidity or light "Not found":** check the 3.3V, GND, SDA and SCL wires of that sensor. The board keeps trying, so a restart is not needed.
- **Dark screen:** check the 5V and GND wires. The backlight runs on 5V.
- **Backlight on, but no text:** check the 3.3V, TFT_CS, TFT_DC, MOSI and SCLK wires, and that the display uses the HX8357D driver.
- **Upside-down picture:** change `TFT_ROTATION` from 1 to 3 in [src/main/main_const.h](src/main/main_const.h).
- **Distorted picture:** use shorter wires or lower `TFT_SPI_SPEED_HZ` in [src/main/main_const.h](src/main/main_const.h).
