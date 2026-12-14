/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show chip information  */
/* 0.3      2026-12-13 tjuphao  Add WiFi status bar    */
/* 0.4      2026-12-13 tjuphao  Add touch calibration  */
/* 0.5      2026-12-13 tjuphao  Add calibration button */
/* 0.6      2026-12-13 tjuphao  Add clock settings     */
/* 0.7      2026-12-13 tjuphao  Add I2C sensors        */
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

// I2C bus for the BH1750 light sensor and the HTU21D temperature and humidity sensor.
// The default data pin, GPIO 21, is used by TOUCH_CS.
#define SENSOR_SDA  27
#define SENSOR_SCL  22

// Lower this if the picture is distorted, for example with long wires
#define TFT_SPI_SPEED_HZ  20000000

// 1 and 3 are landscape (480x320), 0 and 2 are portrait (320x480)
#define TFT_ROTATION  1

// Touch calibration: raw values at the edges of the screen in portrait (rotation 0).
// Used only until a calibration is saved on the board with the touch test.
#define TOUCH_RAW_LEFT    242
#define TOUCH_RAW_RIGHT   3824
#define TOUCH_RAW_TOP     3629
#define TOUCH_RAW_BOTTOM  193

// The BOOT button starts the touch calibration
#define CALIBRATE_BUTTON  0

#define SERIAL_SPEED  115200

// Status bar at the top with the WiFi name and signal. Sizes are in pixels.
#define STATUS_BAR_HEIGHT   28
#define STATUS_MARGIN       8
#define STATUS_TEXT_SIZE    2
#define STATUS_INTERVAL_MS  2000

// Clock at the left of the status bar, set over the internet (NTP).
// The time zone is a POSIX TZ string. This one is US Eastern with daylight saving time.
#define TIME_ZONE     "EST5EDT,M3.2.0,M11.1.0"
#define NTP_SERVER_1  "pool.ntp.org"
#define NTP_SERVER_2  "time.nist.gov"
#define CLOCK_FORMAT  "%Y-%m-%d %H:%M"
#define CLOCK_CHARS   16  // Length of the text made by CLOCK_FORMAT

// Size of the bitmaps in wifi/signal_icon.h
#define SIGNAL_ICON_WIDTH   18
#define SIGNAL_ICON_HEIGHT  18

// Chip information screen, below the status bar. Margin and line gap are in pixels.
#define INFO_TEXT_SIZE  2
#define INFO_MARGIN     16
#define INFO_LINE_GAP   8
#define INFO_LINE_HEIGHT  ( 8 * INFO_TEXT_SIZE + INFO_LINE_GAP )

#endif // MAIN_CONST_H
