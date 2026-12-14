/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Connect in background  */
/*******************************************************/

#ifndef WIFI_CONNECTION_H
#define WIFI_CONNECTION_H

#include <stdint.h>

#define WIFI_CONNECT_TIMEOUT_MS  15000

// Connects to the network set in wifi_credentials.h and waits for the result.
// Returns true when connected, false after the timeout.
// Call Serial.begin() first, the status is printed on the serial port.
bool connectWifi( uint32_t timeoutMs = WIFI_CONNECT_TIMEOUT_MS );

// Connects in the background and tries again when the connection fails or is lost.
// Starts the network clock after the first connection.
void startWifiTask();

#endif // WIFI_CONNECTION_H
