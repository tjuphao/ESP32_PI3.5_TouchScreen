/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show IP address        */
/*******************************************************/

#ifndef WIFI_STATUS_H
#define WIFI_STATUS_H

#include <Adafruit_HX8357.h>

// Shows the network name and a signal icon in the top right corner.
// Draws only when something changed, so it can be called repeatedly.
// Set forceRedraw after the screen was cleared.
void drawWifiStatus( Adafruit_HX8357 &tft, bool forceRedraw = false );

// Shows the IP address on the start screen, at the y position given.
// Draws only when something changed. Set forceRedraw after the screen was cleared.
void drawIpAddress( Adafruit_HX8357 &tft, int16_t y, bool forceRedraw = false );

#endif // WIFI_STATUS_H
