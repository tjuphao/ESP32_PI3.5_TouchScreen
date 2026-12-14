/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show chip information  */
/* 0.3      2026-12-13 tjuphao  Move chip info to file */
/* 0.4      2026-12-13 tjuphao  Update include path    */
/* 0.5      2026-12-13 tjuphao  Connect to WiFi        */
/* 0.6      2026-12-13 tjuphao  Show WiFi status       */
/* 0.7      2026-12-13 tjuphao  Add touchscreen test   */
/* 0.8      2026-12-13 tjuphao  Return from touch test */
/* 0.9      2026-12-13 tjuphao  Show IP and time       */
/* 0.10     2026-12-13 tjuphao  Show room sensors      */
/* 0.11     2026-12-13 tjuphao  Use LVGL for screens   */
/*******************************************************/

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_HX8357.h>
#include <SPI.h>

#include "display/lvgl_display.h"
#include "gui/gui.h"
#include "sensor/room_sensors.h"
#include "system/chip_information.h"
#include "touch/touch_test.h"
#include "wifi/wifi_connection.h"
#include "main_const.h"

// Longest pause between LVGL updates, so touches are not missed
#define MAX_LOOP_DELAY_MS  5

// LVGL needs more than the default 8 KB
SET_LOOP_TASK_STACK_SIZE( 16 * 1024 );

// Hardware SPI. The pins are set in setup().
Adafruit_HX8357 tft = Adafruit_HX8357( &SPI, TFT_CS, TFT_DC, TFT_RST );

void setup()
{
	Serial.begin( SERIAL_SPEED );

	// Keep the touch controller off the shared SPI bus while the display starts.
	pinMode( TOUCH_CS, OUTPUT );
	digitalWrite( TOUCH_CS, HIGH );

	SPI.begin( TFT_SCLK, TFT_MISO, TFT_MOSI, TFT_CS );
	tft.begin( TFT_SPI_SPEED_HZ );
	tft.setRotation( TFT_ROTATION );
	tft.fillScreen( HX8357_BLACK );

	printChipInfo();
	beginRoomSensors();
	const bool touchFound = beginTouchTest();

	if ( !beginLvgl( tft, touchFound ) )
	{
		Serial.println( "Not enough memory for LVGL" );
		tft.setTextSize( 2 );
		tft.setTextColor( HX8357_RED );
		tft.print( "Not enough memory" );
		for ( ;; )
		{
			delay( 1000 );
		}
	}
	createGui();

	// These wait for the sensors and the network, so they run beside the display
	startRoomSensorTask();
	startWifiTask();
}

void loop()
{
	if ( updateTouchTest( tft ) )
	{
		redrawLvgl();
	}

	// The touch test draws directly on the display
	if ( !isTouchTestOpen() )
	{
		const uint32_t waitMs = updateLvgl();
		delay( constrain( waitMs, 1, MAX_LOOP_DELAY_MS ) );
	}
}
