/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef WIFI_CONNECTION_H
#define WIFI_CONNECTION_H

#include <stdint.h>

#define WIFI_CONNECT_TIMEOUT_MS  15000

// Connects to the network set in wifi_credentials.h and waits for the result.
// Returns true when connected, false after the timeout.
// Call Serial.begin() first, the status is printed on the serial port.
bool connectWifi( uint32_t timeoutMs = WIFI_CONNECT_TIMEOUT_MS );

#endif // WIFI_CONNECTION_H
