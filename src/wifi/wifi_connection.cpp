/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Connect in background  */
/*******************************************************/

#include "wifi_connection.h"

#include <Arduino.h>
#include <WiFi.h>

#include "network_clock.h"

#if !__has_include( "wifi_credentials.h" )
#error "Copy src/wifi/wifi_credentials.example.h to src/wifi/wifi_credentials.h and enter your WiFi network."
#endif
#include "wifi_credentials.h"

#define WIFI_POLL_INTERVAL_MS  250

#define WIFI_CHECK_INTERVAL_MS  10000
#define WIFI_TASK_STACK_SIZE    6144
#define WIFI_TASK_PRIORITY      1
#define WIFI_TASK_CORE          0  // The display uses core 1

bool connectWifi( uint32_t timeoutMs )
{
	Serial.printf( "Connecting to WiFi \"%s\"\n", WIFI_SSID );

	WiFi.persistent( false );  // Do not store the credentials in flash settings
	WiFi.mode( WIFI_STA );
	WiFi.begin( WIFI_SSID, WIFI_PASSWORD );

	const uint32_t startMs = millis();
	while ( WiFi.status() != WL_CONNECTED )
	{
		if ( millis() - startMs >= timeoutMs )
		{
			Serial.println( "WiFi connection failed" );
			WiFi.disconnect();
			return false;
		}
		delay( WIFI_POLL_INTERVAL_MS );
	}

	Serial.printf( "WiFi connected, IP address %s\n", WiFi.localIP().toString().c_str() );
	return true;
}

static void runWifiTask( void * )
{
	bool isClockStarted = false;

	for ( ;; )
	{
		if ( WiFi.status() != WL_CONNECTED )
		{
			connectWifi();
		}
		if ( !isClockStarted && WiFi.status() == WL_CONNECTED )
		{
			beginNetworkClock();
			isClockStarted = true;
		}
		delay( WIFI_CHECK_INTERVAL_MS );
	}
}

void startWifiTask()
{
	if ( xTaskCreatePinnedToCore( runWifiTask, "wifi_connect", WIFI_TASK_STACK_SIZE, NULL,
		WIFI_TASK_PRIORITY, NULL, WIFI_TASK_CORE ) != pdPASS )
	{
		Serial.println( "WiFi task could not be started" );
	}
}
