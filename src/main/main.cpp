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
/*******************************************************/

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_HX8357.h>
#include <SPI.h>

#include "sensor/room_sensors.h"
#include "system/chip_information.h"
#include "touch/touch_test.h"
#include "wifi/network_clock.h"
#include "wifi/wifi_connection.h"
#include "wifi/wifi_status.h"
#include "main_const.h"

// Hardware SPI. The pins are set in setup().
Adafruit_HX8357 tft = Adafruit_HX8357( &SPI, TFT_CS, TFT_DC, TFT_RST );

// Positions of the lines that change on the start screen
static int16_t ipAddressY = 0;
static int16_t sensorsY = 0;

// Draws the start screen: chip information, IP address, sensors, touch test hint and status bar.
void drawStartScreen()
{
	ipAddressY = printChipInfo( tft );
	sensorsY = ipAddressY + INFO_LINE_HEIGHT;
	drawIpAddress( tft, ipAddressY, true );
	drawRoomSensors( tft, sensorsY );
	drawTouchTestHint( tft );
	drawWifiStatus( tft, true );
	drawNetworkClock( tft, true );
}

void setup()
{
	Serial.begin( SERIAL_SPEED );

	// Keep the touch controller off the shared SPI bus while the display starts.
	pinMode( TOUCH_CS, OUTPUT );
	digitalWrite( TOUCH_CS, HIGH );

	SPI.begin( TFT_SCLK, TFT_MISO, TFT_MOSI, TFT_CS );
	tft.begin( TFT_SPI_SPEED_HZ );
	tft.setRotation( TFT_ROTATION );

	beginRoomSensors();
	beginTouchTest();
	drawStartScreen();
	connectWifi();
	beginNetworkClock();
}

void loop()
{
	static uint32_t lastStatusMs = 0;

	if ( millis() - lastStatusMs >= STATUS_INTERVAL_MS )
	{
		lastStatusMs = millis();
		drawWifiStatus( tft );
		drawNetworkClock( tft );
		if ( !isTouchTestOpen() )
		{
			drawIpAddress( tft, ipAddressY );
			drawRoomSensors( tft, sensorsY );
		}
	}

	if ( updateTouchTest( tft ) )
	{
		drawStartScreen();
	}
}
