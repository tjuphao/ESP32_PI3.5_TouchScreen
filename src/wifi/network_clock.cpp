/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Move drawing to LVGL   */
/*******************************************************/

#include "network_clock.h"

#include <Arduino.h>
#include <time.h>

#include "main/main_const.h"

// The clock starts in 1970. A later time than this (2024-01-01) means it was set.
#define EARLIEST_VALID_TIME  1704067200

void beginNetworkClock()
{
	configTzTime( TIME_ZONE, NTP_SERVER_1, NTP_SERVER_2 );
}

bool readNetworkClock( struct tm &localTime )
{
	const time_t now = time( NULL );
	if ( now < EARLIEST_VALID_TIME )
	{
		return false;
	}
	localtime_r( &now, &localTime );
	return true;
}
