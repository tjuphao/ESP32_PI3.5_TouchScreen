/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Add touch calibration  */
/* 0.3      2026-12-13 tjuphao  Add exit button        */
/* 0.4      2026-12-13 tjuphao  Add isTouchTestOpen    */
/*******************************************************/

#include "touch_test.h"

#include <Arduino.h>

#include "main/main_const.h"
#include "touch_calibration.h"
#include "touch_screen.h"

// Layout in pixels
#define TOOLBAR_HEIGHT  44
#define TOOLBAR_MARGIN  8
#define LINE_HEIGHT     20
#define BUTTON_WIDTH    64
#define DRAW_TOP        ( STATUS_BAR_HEIGHT + TOOLBAR_HEIGHT )
#define DOT_RADIUS      3

#define TEXT_INTERVAL_MS  100  // Time between coordinate updates
#define HOLD_TIMEOUT_MS   5000 // Longest wait for the finger to be lifted

static bool touchFound = false;
static bool isOpen = false;

static void clearDrawing( Adafruit_HX8357 &tft )
{
	tft.fillRect( 0, DRAW_TOP, tft.width(), tft.height() - DRAW_TOP, HX8357_BLACK );
	tft.drawFastHLine( 0, DRAW_TOP, tft.width(), HX8357_WHITE );
}

static void drawButton( Adafruit_HX8357 &tft, int16_t x, const char *label )
{
	tft.drawRect( x, STATUS_BAR_HEIGHT, BUTTON_WIDTH, TOOLBAR_HEIGHT, HX8357_WHITE );
	tft.setTextSize( 2 );
	tft.setTextColor( HX8357_WHITE );
	tft.setCursor( x + ( BUTTON_WIDTH - (int16_t)strlen( label ) * 12 ) / 2, STATUS_BAR_HEIGHT + 14 );
	tft.print( label );
}

static void openTestScreen( Adafruit_HX8357 &tft )
{
	tft.fillRect( 0, STATUS_BAR_HEIGHT, tft.width(), TOOLBAR_HEIGHT, HX8357_BLACK );
	clearDrawing( tft );

	drawButton( tft, tft.width() - 3 * BUTTON_WIDTH, "Cal" );
	drawButton( tft, tft.width() - 2 * BUTTON_WIDTH, "Clear" );
	drawButton( tft, tft.width() - BUTTON_WIDTH, "Exit" );
}

static void showCoordinates( Adafruit_HX8357 &tft, const TouchPoint &point )
{
	// The black text background overwrites the previous values
	tft.setTextSize( 2 );
	tft.setTextColor( HX8357_WHITE, HX8357_BLACK );
	tft.setCursor( TOOLBAR_MARGIN, STATUS_BAR_HEIGHT + 4 );
	tft.printf( "X%-3d Y%-3d", point.x, point.y );
	tft.setTextSize( 1 );
	tft.setCursor( TOOLBAR_MARGIN, STATUS_BAR_HEIGHT + 8 + LINE_HEIGHT );
	tft.printf( "Raw %-4u %-4u Z %-3u", point.rawX, point.rawY, point.rawZ );

	Serial.printf( "Touch x=%d y=%d raw x=%u y=%u z=%u\n", point.x, point.y, point.rawX, point.rawY, point.rawZ );
}

void beginTouchTest()
{
	pinMode( CALIBRATE_BUTTON, INPUT_PULLUP );

	touchFound = beginTouch();
	if ( touchFound )
	{
		Serial.println( loadTouchCalibration() ? "Saved touch calibration loaded" : "No saved touch calibration" );
	}

	Serial.println( touchFound ? "Touch controller found" : "Touch controller not found" );
}

void drawTouchTestHint( Adafruit_HX8357 &tft )
{
	const char *message = touchFound ? "Touch screen to test" : "Touch not found";

	tft.setTextSize( 2 );
	tft.setTextColor( touchFound ? HX8357_GREEN : HX8357_RED );
	tft.setCursor( INFO_MARGIN, tft.height() - 24 );
	tft.print( message );
}

bool isTouchTestOpen()
{
	return isOpen;
}

bool updateTouchTest( Adafruit_HX8357 &tft )
{
	static uint32_t lastTouchMs = 0;
	static uint32_t lastTextMs = 0;

	if ( !touchFound )
	{
		return false;
	}

	// The button also works when the touch position is too far off to use the screen
	if ( digitalRead( CALIBRATE_BUTTON ) == LOW )
	{
		runTouchCalibration( tft );
		openTestScreen( tft );
		isOpen = true;
		return false;
	}

	TouchPoint point;
	if ( !readTouch( tft, point ) )
	{
		return false;
	}

	const uint32_t nowMs = millis();
	const bool isNewTouch = ( nowMs - lastTouchMs >= TOUCH_RELEASE_TIME_MS );
	lastTouchMs = nowMs;

	if ( !isOpen )
	{
		isOpen = true;
		openTestScreen( tft );
		// Otherwise the same touch could press a button
		waitForTouchRelease( HOLD_TIMEOUT_MS );
		return false;
	}

	if ( isNewTouch || nowMs - lastTextMs >= TEXT_INTERVAL_MS )
	{
		lastTextMs = nowMs;
		showCoordinates( tft, point );
	}

	if ( point.y > DRAW_TOP + DOT_RADIUS )
	{
		tft.fillCircle( point.x, point.y, DOT_RADIUS, HX8357_YELLOW );
	}
	else if ( isNewTouch && point.y >= STATUS_BAR_HEIGHT && point.y < DRAW_TOP )
	{
		if ( point.x >= tft.width() - BUTTON_WIDTH )
		{
			// Otherwise the same touch would open the test again
			waitForTouchRelease( HOLD_TIMEOUT_MS );
			isOpen = false;
			return true;
		}
		else if ( point.x >= tft.width() - 2 * BUTTON_WIDTH )
		{
			clearDrawing( tft );
		}
		else if ( point.x >= tft.width() - 3 * BUTTON_WIDTH )
		{
			runTouchCalibration( tft );
			openTestScreen( tft );
		}
	}
	return false;
}
