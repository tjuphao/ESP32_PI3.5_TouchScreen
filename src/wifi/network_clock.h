/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef NETWORK_CLOCK_H
#define NETWORK_CLOCK_H

#include <Adafruit_HX8357.h>

// Starts setting the time over the internet (NTP), in the background.
// Call connectWifi() first. The time is updated again every hour.
void beginNetworkClock();

// Shows the date and time in the top left corner, or nothing until the time is known.
// Draws only when something changed, so it can be called repeatedly.
// Set forceRedraw after the screen was cleared.
void drawNetworkClock( Adafruit_HX8357 &tft, bool forceRedraw = false );

#endif // NETWORK_CLOCK_H
