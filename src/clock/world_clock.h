/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef WORLD_CLOCK_H
#define WORLD_CLOCK_H

#include <time.h>

#define WORLD_CITY_COUNT  4

enum DayPeriod
{
	PERIOD_MORNING,
	PERIOD_AFTERNOON,
	PERIOD_EVENING,
	PERIOD_NIGHT,
	PERIOD_COUNT
};

// One change to or from daylight saving time. All cities here change on a Sunday at 02:00
// standard time.
struct DstSwitch
{
	int month;   // 1 to 12, or 0 when the city has no daylight saving time
	int sunday;  // 1 for the first Sunday of the month, 5 for the last
};

struct WorldCity
{
	const char *name;
	const char *country;
	int utcOffsetMinutes;  // Without daylight saving time
	DstSwitch dstStart;
	DstSwitch dstEnd;
};

extern const WorldCity worldCities[WORLD_CITY_COUNT];

// Converts a UTC time to the local time in this city, with daylight saving time.
void getCityTime( const WorldCity &city, time_t utc, struct tm &cityTime );

// Returns the part of the day for an hour from 0 to 23.
DayPeriod getDayPeriod( int hour );

#endif // WORLD_CLOCK_H
