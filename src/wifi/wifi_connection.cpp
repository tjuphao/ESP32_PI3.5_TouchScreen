/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#include "wifi_connection.h"

#include <Arduino.h>
#include <WiFi.h>

#if !__has_include( "wifi_credentials.h" )
#error "Copy src/wifi/wifi_credentials.example.h to src/wifi/wifi_credentials.h and enter your WiFi network."
#endif
#include "wifi_credentials.h"

#define WIFI_POLL_INTERVAL_MS  250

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
