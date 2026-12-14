/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show IP address        */
/* 0.3      2026-12-13 tjuphao  Move drawing to LVGL   */
/*******************************************************/

#ifndef WIFI_STATUS_H
#define WIFI_STATUS_H

struct WifiInfo
{
	bool connected;
	int rssi;            // Signal strength in dBm
	int bars;            // 1 to 4, or 0 when not connected
	char ssid[33];       // Network name
	char ipAddress[16];
};

// Reads the current state of the WiFi connection.
void readWifiInfo( WifiInfo &info );

#endif // WIFI_STATUS_H
