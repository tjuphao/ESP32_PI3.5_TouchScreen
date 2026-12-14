/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Share wait for release */
/*******************************************************/

#include "touch_calibration.h"

#include <Arduino.h>
#include <Preferences.h>
#include <algorithm>

#include "main/main_const.h"
#include "touch_screen.h"

// Place in the flash settings where the calibration is saved
#define STORAGE_NAMESPACE  "touch"
#define STORAGE_KEY        "calibration"

#define TARGET_COUNT   5
#define TARGET_MARGIN  30  // Distance of the crosshairs from the edges in pixels
#define TARGET_RADIUS  12

#define SAMPLE_COUNT      16     // Samples for each crosshair
#define SETTLE_TIME_MS    50     // Ignore the first samples of a touch
#define TOUCH_TIMEOUT_MS  30000  // Cancel when a crosshair is not touched
#define MESSAGE_TIME_MS   1500

// Largest accepted distance in pixels between a crosshair and its measured position
#define MAX_ERROR  12.0

struct Target
{
	int16_t x;  // Position on the display in portrait
	int16_t y;
	uint16_t rawX;
	uint16_t rawY;
};

static void showMessage( Adafruit_HX8357 &tft, const char *text, uint16_t color )
{
	tft.fillRect( 0, STATUS_BAR_HEIGHT, tft.width(), tft.height() - STATUS_BAR_HEIGHT, HX8357_BLACK );
	tft.setTextSize( 2 );
	tft.setTextColor( color );
	tft.setCursor( ( tft.width() - (int16_t)strlen( text ) * 12 ) / 2, tft.height() / 2 - 60 );
	tft.print( text );
}

static void drawCrosshair( Adafruit_HX8357 &tft, int16_t x, int16_t y, uint16_t color )
{
	tft.drawFastHLine( x - TARGET_RADIUS, y, 2 * TARGET_RADIUS + 1, color );
	tft.drawFastVLine( x, y - TARGET_RADIUS, 2 * TARGET_RADIUS + 1, color );
	tft.drawCircle( x, y, TARGET_RADIUS / 2, color );
}

// Waits until the screen is held long enough and returns the median position.
static bool measureTouch( uint16_t &rawX, uint16_t &rawY )
{
	uint16_t samplesX[SAMPLE_COUNT];
	uint16_t samplesY[SAMPLE_COUNT];
	int count = 0;
	bool isTouched = false;
	uint32_t touchStartMs = 0;
	uint32_t lastSampleMs = 0;
	const uint32_t startMs = millis();

	while ( count < SAMPLE_COUNT )
	{
		const uint32_t nowMs = millis();
		uint16_t x, y;
		uint8_t z;

		if ( nowMs - startMs >= TOUCH_TIMEOUT_MS )
		{
			return false;
		}

		if ( readRawTouch( x, y, z ) )
		{
			if ( !isTouched )
			{
				isTouched = true;
				touchStartMs = nowMs;
			}
			lastSampleMs = nowMs;
			if ( nowMs - touchStartMs >= SETTLE_TIME_MS )
			{
				samplesX[count] = x;
				samplesY[count] = y;
				count++;
			}
		}
		else if ( isTouched && nowMs - lastSampleMs >= TOUCH_RELEASE_TIME_MS )
		{
			// Released too early, start again
			isTouched = false;
			count = 0;
		}
		delay( 5 );
	}

	std::sort( samplesX, samplesX + SAMPLE_COUNT );
	std::sort( samplesY, samplesY + SAMPLE_COUNT );
	rawX = samplesX[SAMPLE_COUNT / 2];
	rawY = samplesY[SAMPLE_COUNT / 2];
	return true;
}

// Calculates the calibration that fits all crosshairs best (least squares).
// This also corrects swapped, mirrored and slightly rotated axes.
static bool calculateCalibration( const Target *targets, TouchCalibration &result )
{
	double meanRawX = 0, meanRawY = 0, meanX = 0, meanY = 0;
	for ( int i = 0; i < TARGET_COUNT; i++ )
	{
		meanRawX += (double)targets[i].rawX / TARGET_COUNT;
		meanRawY += (double)targets[i].rawY / TARGET_COUNT;
		meanX += (double)targets[i].x / TARGET_COUNT;
		meanY += (double)targets[i].y / TARGET_COUNT;
	}

	double sumXX = 0, sumYY = 0, sumXY = 0;
	double sumXScreenX = 0, sumYScreenX = 0, sumXScreenY = 0, sumYScreenY = 0;
	for ( int i = 0; i < TARGET_COUNT; i++ )
	{
		const double rawX = targets[i].rawX - meanRawX;
		const double rawY = targets[i].rawY - meanRawY;
		const double x = targets[i].x - meanX;
		const double y = targets[i].y - meanY;

		sumXX += rawX * rawX;
		sumYY += rawY * rawY;
		sumXY += rawX * rawY;
		sumXScreenX += rawX * x;
		sumYScreenX += rawY * x;
		sumXScreenY += rawX * y;
		sumYScreenY += rawY * y;
	}

	const double determinant = sumXX * sumYY - sumXY * sumXY;
	if ( determinant < 1.0 )
	{
		return false;
	}

	result.xFromRawX = ( sumXScreenX * sumYY - sumYScreenX * sumXY ) / determinant;
	result.xFromRawY = ( sumYScreenX * sumXX - sumXScreenX * sumXY ) / determinant;
	result.xOffset = meanX - result.xFromRawX * meanRawX - result.xFromRawY * meanRawY;
	result.yFromRawX = ( sumXScreenY * sumYY - sumYScreenY * sumXY ) / determinant;
	result.yFromRawY = ( sumYScreenY * sumXX - sumXScreenY * sumXY ) / determinant;
	result.yOffset = meanY - result.yFromRawX * meanRawX - result.yFromRawY * meanRawY;

	// Reject the result when a crosshair was missed
	bool isAccurate = true;
	for ( int i = 0; i < TARGET_COUNT; i++ )
	{
		const Target &target = targets[i];
		const double x = result.xFromRawX * target.rawX + result.xFromRawY * target.rawY + result.xOffset;
		const double y = result.yFromRawX * target.rawX + result.yFromRawY * target.rawY + result.yOffset;
		const double error = hypot( x - target.x, y - target.y );

		Serial.printf( "Crosshair %d: raw x=%u y=%u, error %.1f pixels\n", i + 1, target.rawX, target.rawY, error );
		if ( error > MAX_ERROR )
		{
			isAccurate = false;
		}
	}
	return isAccurate;
}

static bool saveTouchCalibration( const TouchCalibration &calibration )
{
	Preferences preferences;
	if ( !preferences.begin( STORAGE_NAMESPACE, false ) )
	{
		return false;
	}
	const size_t written = preferences.putBytes( STORAGE_KEY, &calibration, sizeof( calibration ) );
	preferences.end();
	return written == sizeof( calibration );
}

bool loadTouchCalibration()
{
	Preferences preferences;
	TouchCalibration calibration;

	// Opened for writing, because reading a namespace that does not exist logs an error
	if ( !preferences.begin( STORAGE_NAMESPACE, false ) )
	{
		return false;
	}
	const bool isSaved = preferences.isKey( STORAGE_KEY )
		&& preferences.getBytes( STORAGE_KEY, &calibration, sizeof( calibration ) ) == sizeof( calibration );
	preferences.end();

	if ( isSaved )
	{
		setTouchCalibration( calibration );
	}
	return isSaved;
}

static bool measureTargets( Adafruit_HX8357 &tft, Target *targets )
{
	const int16_t left = TARGET_MARGIN;
	const int16_t right = tft.width() - 1 - TARGET_MARGIN;
	const int16_t top = STATUS_BAR_HEIGHT + TARGET_MARGIN;
	const int16_t bottom = tft.height() - 1 - TARGET_MARGIN;
	const int16_t positions[TARGET_COUNT][2] = {
		{ left, top },
		{ right, top },
		{ right, bottom },
		{ left, bottom },
		{ (int16_t)( ( left + right ) / 2 ), (int16_t)( ( top + bottom ) / 2 ) }
	};

	showMessage( tft, "Touch and hold the cross", HX8357_WHITE );

	for ( int i = 0; i < TARGET_COUNT; i++ )
	{
		const int16_t x = positions[i][0];
		const int16_t y = positions[i][1];

		if ( !waitForTouchRelease( TOUCH_TIMEOUT_MS ) )
		{
			return false;
		}

		drawCrosshair( tft, x, y, HX8357_YELLOW );
		if ( !measureTouch( targets[i].rawX, targets[i].rawY ) )
		{
			return false;
		}
		drawCrosshair( tft, x, y, HX8357_GREEN );

		screenToPortrait( tft, x, y, targets[i].x, targets[i].y );
	}
	return waitForTouchRelease( TOUCH_TIMEOUT_MS );
}

bool runTouchCalibration( Adafruit_HX8357 &tft )
{
	Target targets[TARGET_COUNT];
	TouchCalibration calibration;

	Serial.println( "Touch calibration started" );

	if ( !measureTargets( tft, targets ) )
	{
		Serial.println( "Touch calibration timed out" );
		showMessage( tft, "Calibration cancelled", HX8357_RED );
		delay( MESSAGE_TIME_MS );
		return false;
	}
	if ( !calculateCalibration( targets, calibration ) )
	{
		Serial.println( "Touch calibration failed" );
		showMessage( tft, "Not accurate, try again", HX8357_RED );
		delay( MESSAGE_TIME_MS );
		return false;
	}

	setTouchCalibration( calibration );
	const bool isSaved = saveTouchCalibration( calibration );
	Serial.println( isSaved ? "Touch calibration saved" : "Touch calibration could not be saved" );
	showMessage( tft, isSaved ? "Calibration saved" : "Calibrated, not saved", isSaved ? HX8357_GREEN : HX8357_RED );
	delay( MESSAGE_TIME_MS );
	return true;
}
