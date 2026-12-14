/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Move drawing to LVGL   */
/*******************************************************/

#ifndef NETWORK_CLOCK_H
#define NETWORK_CLOCK_H

#include <time.h>

// Starts setting the time over the internet (NTP), in the background.
// Call connectWifi() first. The time is updated again every hour.
void beginNetworkClock();

// Reads the local date and time. Returns false until the time is known.
bool readNetworkClock( struct tm &localTime );

#endif // NETWORK_CLOCK_H
