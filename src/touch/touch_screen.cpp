/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Add touch calibration  */
/* 0.3      2026-12-13 tjuphao  Add exit button        */
/*******************************************************/

#include "touch_screen.h"

#include <Arduino.h>
#include <Adafruit_STMPE610.h>
#include <SPI.h>

#include "main/main_const.h"

// The controller stores up to 128 samples
#define TOUCH_MAX_SAMPLES  128

static Adafruit_STMPE610 touch = Adafruit_STMPE610( TOUCH_CS, &SPI );

// Size of the display in portrait
static const int16_t WIDTH = HX8357_TFTWIDTH;
static const int16_t HEIGHT = HX8357_TFTHEIGHT;

// Used until a saved calibration is loaded
static const float SCALE_X = (float)( WIDTH - 1 ) / ( TOUCH_RAW_RIGHT - TOUCH_RAW_LEFT );
static const float SCALE_Y = (float)( HEIGHT - 1 ) / ( TOUCH_RAW_BOTTOM - TOUCH_RAW_TOP );
static TouchCalibration calibration = {
	SCALE_X, 0, -SCALE_X * TOUCH_RAW_LEFT,
	0, SCALE_Y, -SCALE_Y * TOUCH_RAW_TOP
};

bool beginTouch()
{
	return touch.begin();
}

void setTouchCalibration( const TouchCalibration &newCalibration )
{
	calibration = newCalibration;
}

bool readRawTouch( uint16_t &rawX, uint16_t &rawY, uint8_t &rawZ )
{
	// Read all waiting samples and keep the last one. The limit prevents
	// an endless loop if the controller is disconnected.
	int samples = 0;
	while ( samples < TOUCH_MAX_SAMPLES && !touch.bufferEmpty() )
	{
		touch.readData( &rawX, &rawY, &rawZ );
		samples++;
	}
	return samples > 0;
}

bool waitForTouchRelease( uint32_t timeoutMs )
{
	const uint32_t startMs = millis();
	uint32_t lastSampleMs = startMs;
	uint16_t rawX, rawY;
	uint8_t rawZ;

	while ( millis() - lastSampleMs < TOUCH_RELEASE_TIME_MS )
	{
		if ( readRawTouch( rawX, rawY, rawZ ) )
		{
			lastSampleMs = millis();
		}
		if ( millis() - startMs >= timeoutMs )
		{
			return false;
		}
		delay( 5 );
	}
	return true;
}

void screenToPortrait( Adafruit_HX8357 &tft, int16_t x, int16_t y, int16_t &portraitX, int16_t &portraitY )
{
	switch ( tft.getRotation() )
	{
		case 1:
			portraitX = WIDTH - 1 - y;
			portraitY = x;
			break;
		case 2:
			portraitX = WIDTH - 1 - x;
			portraitY = HEIGHT - 1 - y;
			break;
		case 3:
			portraitX = y;
			portraitY = HEIGHT - 1 - x;
			break;
		default:
			portraitX = x;
			portraitY = y;
			break;
	}
}

bool readTouch( Adafruit_HX8357 &tft, TouchPoint &point )
{
	if ( !readRawTouch( point.rawX, point.rawY, point.rawZ ) )
	{
		return false;
	}

	// Position on the display in portrait (rotation 0)
	const long portraitX = lroundf( calibration.xFromRawX * point.rawX + calibration.xFromRawY * point.rawY + calibration.xOffset );
	const long portraitY = lroundf( calibration.yFromRawX * point.rawX + calibration.yFromRawY * point.rawY + calibration.yOffset );
	const int16_t x = constrain( portraitX, 0, WIDTH - 1 );
	const int16_t y = constrain( portraitY, 0, HEIGHT - 1 );

	switch ( tft.getRotation() )
	{
		case 1:
			point.x = y;
			point.y = WIDTH - 1 - x;
			break;
		case 2:
			point.x = WIDTH - 1 - x;
			point.y = HEIGHT - 1 - y;
			break;
		case 3:
			point.x = HEIGHT - 1 - y;
			point.y = x;
			break;
		default:
			point.x = x;
			point.y = y;
			break;
	}
	return true;
}
