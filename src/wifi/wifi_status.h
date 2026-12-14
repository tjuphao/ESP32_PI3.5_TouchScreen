/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef WIFI_STATUS_H
#define WIFI_STATUS_H

#include <Adafruit_HX8357.h>

// Shows the network name and a signal icon in the top right corner.
// Draws only when something changed, so it can be called repeatedly.
// Set forceRedraw after the screen was cleared.
void drawWifiStatus( Adafruit_HX8357 &tft, bool forceRedraw = false );

#endif // WIFI_STATUS_H
