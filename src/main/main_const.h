/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef MAIN_CONST_H
#define MAIN_CONST_H

/* Hardware configuration and wiring information
PiTFT 3.5" (HX8357D, 320x480) to Ayarafun Node32s

Header pin  Signal             Node32s
1           3.3V               3V3
2 (or 4)    5V (backlight)     5V / VIN
6           GND                GND
19          MOSI               23
21          MISO               19
23          SCLK               18
24          TFT_CS             17
22          TFT_DC             16
26          RT_CS (touch)      21
*/
#define TFT_MOSI   23
#define TFT_MISO   19
#define TFT_SCLK   18
#define TFT_CS     17
#define TFT_DC     16
#define TFT_RST    -1  // Not wired, the display is reset by a command
#define TOUCH_CS   21

// Lower this if the picture is distorted, for example with long wires
#define TFT_SPI_SPEED_HZ  20000000

// 1 and 3 are landscape (480x320), 0 and 2 are portrait (320x480)
#define TFT_ROTATION  1

#define SERIAL_SPEED  115200

#define HELLO_TEXT       "Hello World"
#define HELLO_TEXT_SIZE  6

#endif // MAIN_CONST_H
