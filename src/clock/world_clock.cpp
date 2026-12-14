/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#include "world_clock.h"

// First hour of each part of the day
#define MORNING_HOUR    5
#define AFTERNOON_HOUR  12
#define EVENING_HOUR    17
#define NIGHT_HOUR      21

#define DST_SWITCH_HOUR  2  // Standard time
#define DST_SECONDS      3600

const WorldCity worldCities[WORLD_CITY_COUNT] = {
	{ "Madrid", "Spain", 60, { 3, 5 }, { 10, 5 } },
	{ "Bangalore", "India", 330, { 0, 0 }, { 0, 0 } },
	{ "Bangkok", "Thailand", 420, { 0, 0 }, { 0, 0 } },
	{ "Melbourne", "Australia", 600, { 10, 1 }, { 4, 1 } }
};

// Returns true when this change already happened in the current year.
static bool isAfterSwitch( const struct tm &standardTime, const DstSwitch &dstSwitch )
{
	static const int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

	const int month = standardTime.tm_mon + 1;
	if ( month != dstSwitch.month )
	{
		return month > dstSwitch.month;
	}

	// Day of the first Sunday of this month, then of the Sunday that is needed
	int day = ( standardTime.tm_mday - standardTime.tm_wday + 34 ) % 7 + 1;
	for ( int i = 1; i < dstSwitch.sunday && day + 7 <= daysInMonth[month - 1]; i++ )
	{
		day += 7;
	}

	if ( standardTime.tm_mday != day )
	{
		return standardTime.tm_mday > day;
	}
	return standardTime.tm_hour >= DST_SWITCH_HOUR;
}

static bool isDaylightSaving( const WorldCity &city, const struct tm &standardTime )
{
	if ( city.dstStart.month == 0 )
	{
		return false;
	}

	const bool isStarted = isAfterSwitch( standardTime, city.dstStart );
	const bool isEnded = isAfterSwitch( standardTime, city.dstEnd );

	// In the southern hemisphere it starts late in the year and ends early in the next year
	return ( city.dstStart.month < city.dstEnd.month ) ? ( isStarted && !isEnded ) : ( isStarted || !isEnded );
}

void getCityTime( const WorldCity &city, time_t utc, struct tm &cityTime )
{
	time_t local = utc + city.utcOffsetMinutes * 60;
	gmtime_r( &local, &cityTime );

	if ( isDaylightSaving( city, cityTime ) )
	{
		local += DST_SECONDS;
		gmtime_r( &local, &cityTime );
		cityTime.tm_isdst = 1;
	}
}

DayPeriod getDayPeriod( int hour )
{
	if ( hour < MORNING_HOUR || hour >= NIGHT_HOUR ) return PERIOD_NIGHT;
	if ( hour < AFTERNOON_HOUR ) return PERIOD_MORNING;
	if ( hour < EVENING_HOUR ) return PERIOD_AFTERNOON;
	return PERIOD_EVENING;
}
