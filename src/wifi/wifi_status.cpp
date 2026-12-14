/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show IP address        */
/* 0.3      2026-12-13 tjuphao  Move drawing to LVGL   */
/*******************************************************/

#include "wifi_status.h"

#include <Arduino.h>
#include <WiFi.h>

// Converts the signal strength in dBm to 1 to 4 bars.
static int signalBars( int rssi )
{
	if ( rssi >= -55 ) return 4;
	if ( rssi >= -65 ) return 3;
	if ( rssi >= -75 ) return 2;
	return 1;
}

void readWifiInfo( WifiInfo &info )
{
	info.connected = ( WiFi.status() == WL_CONNECTED );
	info.rssi = info.connected ? WiFi.RSSI() : 0;
	info.bars = info.connected ? signalBars( info.rssi ) : 0;
	strlcpy( info.ssid, info.connected ? WiFi.SSID().c_str() : "", sizeof( info.ssid ) );
	strlcpy( info.ipAddress, info.connected ? WiFi.localIP().toString().c_str() : "", sizeof( info.ipAddress ) );
}
