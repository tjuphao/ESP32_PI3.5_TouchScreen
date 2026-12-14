/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Add touch calibration  */
/* 0.3      2026-12-13 tjuphao  Add exit button        */
/*******************************************************/

#ifndef TOUCH_SCREEN_H
#define TOUCH_SCREEN_H

#include <Adafruit_HX8357.h>

// The screen counts as released after this time without samples
#define TOUCH_RELEASE_TIME_MS  200

struct TouchPoint
{
	int16_t x;      // Screen position in pixels, for the current rotation
	int16_t y;
	uint16_t rawX;  // Values from the touch controller, for calibration
	uint16_t rawY;
	uint8_t rawZ;
};

// Converts raw values to a position on the display in portrait (rotation 0):
// position = fromRawX * rawX + fromRawY * rawY + offset
struct TouchCalibration
{
	float xFromRawX;
	float xFromRawY;
	float xOffset;
	float yFromRawX;
	float yFromRawY;
	float yOffset;
};

// Starts the STMPE610 touch controller. Call SPI.begin() first.
// Returns false when the controller does not answer.
bool beginTouch();

// Reads the newest touch. Returns false when the screen was not touched.
bool readTouch( Adafruit_HX8357 &tft, TouchPoint &point );

// Reads only the newest raw values. Returns false when the screen was not touched.
bool readRawTouch( uint16_t &rawX, uint16_t &rawY, uint8_t &rawZ );

// Waits until the screen is released. Returns false after the timeout.
bool waitForTouchRelease( uint32_t timeoutMs );

// Replaces the calibration used by readTouch().
void setTouchCalibration( const TouchCalibration &calibration );

// Converts a screen position in the current rotation to the position in portrait.
void screenToPortrait( Adafruit_HX8357 &tft, int16_t x, int16_t y, int16_t &portraitX, int16_t &portraitY );

#endif // TOUCH_SCREEN_H
