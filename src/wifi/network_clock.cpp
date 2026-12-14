/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#include "network_clock.h"

#include <Arduino.h>
#include <time.h>

#include "main/main_const.h"

#define FONT_HEIGHT  8  // Built-in font at text size 1

// The clock starts in 1970. A later time than this (2024-01-01) means it was set.
#define EARLIEST_VALID_TIME  1704067200

void beginNetworkClock()
{
	configTzTime( TIME_ZONE, NTP_SERVER_1, NTP_SERVER_2 );
}

void drawNetworkClock( Adafruit_HX8357 &tft, bool forceRedraw )
{
	static char lastText[CLOCK_CHARS + 1] = "";

	const time_t now = time( NULL );
	if ( now < EARLIEST_VALID_TIME )
	{
		return;
	}

	struct tm localTime;
	char text[CLOCK_CHARS + 1] = "";
	localtime_r( &now, &localTime );
	strftime( text, sizeof( text ), CLOCK_FORMAT, &localTime );

	if ( !forceRedraw && strcmp( text, lastText ) == 0 )
	{
		return;
	}
	if ( lastText[0] == '\0' )
	{
		Serial.printf( "Time set over the network: %s\n", text );
	}
	strcpy( lastText, text );

	// The black text background overwrites the previous time
	tft.setTextSize( STATUS_TEXT_SIZE );
	tft.setTextColor( HX8357_WHITE, HX8357_BLACK );
	tft.setCursor( STATUS_MARGIN, ( STATUS_BAR_HEIGHT - FONT_HEIGHT * STATUS_TEXT_SIZE ) / 2 );
	tft.print( text );
}
