/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show IP address        */
/*******************************************************/

#include "wifi_status.h"

#include <Arduino.h>
#include <WiFi.h>

#include "main/main_const.h"
#include "signal_icon.h"

#define ICON_TEXT_GAP    8
#define COLOR_BAR_EMPTY  0x4208  // Dark gray

// Size of one character of the built-in font at text size 1
#define FONT_WIDTH   6
#define FONT_HEIGHT  8

// Converts the signal strength in dBm to 1 to 4 bars.
static int signalBars( int rssi )
{
	if ( rssi >= -55 ) return 4;
	if ( rssi >= -65 ) return 3;
	if ( rssi >= -75 ) return 2;
	return 1;
}

// Draws the icon from signal_icon.h. Bars above the signal strength are gray.
static void drawSignalIcon( Adafruit_HX8357 &tft, int16_t x, int16_t y, int bars )
{
	// Number of icon columns that contain the first 0 to 4 bars
	static const uint8_t filledColumns[] = { 0, 4, 9, 13, SIGNAL_ICON_WIDTH };
	const int bytesPerRow = ( SIGNAL_ICON_WIDTH + 7 ) / 8;

	if ( bars == 0 )
	{
		tft.drawBitmap( x, y, signalOffIconBitmap, SIGNAL_ICON_WIDTH, SIGNAL_ICON_HEIGHT, HX8357_RED );
		return;
	}

	tft.drawBitmap( x, y, signalIconBitmap, SIGNAL_ICON_WIDTH, SIGNAL_ICON_HEIGHT, COLOR_BAR_EMPTY );
	for ( int row = 0; row < SIGNAL_ICON_HEIGHT; row++ )
	{
		for ( int column = 0; column < filledColumns[bars]; column++ )
		{
			const uint8_t data = pgm_read_byte( &signalIconBitmap[row * bytesPerRow + column / 8] );
			if ( data & ( 0x80 >> ( column % 8 ) ) )
			{
				tft.drawPixel( x + column, y + row, HX8357_GREEN );
			}
		}
	}
}

void drawWifiStatus( Adafruit_HX8357 &tft, bool forceRedraw )
{
	static String lastName;
	static int lastBars = -1;

	const bool connected = ( WiFi.status() == WL_CONNECTED );
	const int bars = connected ? signalBars( WiFi.RSSI() ) : 0;
	String name = connected ? WiFi.SSID() : String( "No WiFi" );

	if ( !forceRedraw && bars == lastBars && name == lastName )
	{
		return;
	}
	lastBars = bars;
	lastName = name;

	const int16_t iconX = tft.width() - STATUS_MARGIN - SIGNAL_ICON_WIDTH;
	const int16_t iconY = ( STATUS_BAR_HEIGHT - SIGNAL_ICON_HEIGHT ) / 2;
	const int16_t textRight = iconX - ICON_TEXT_GAP;
	const int16_t charWidth = FONT_WIDTH * STATUS_TEXT_SIZE;

	// Shorten names that would reach the clock on the left
	const int16_t textLeft = STATUS_MARGIN + ( CLOCK_CHARS + 1 ) * charWidth;
	const unsigned int maxChars = ( textRight - textLeft ) / charWidth;
	if ( name.length() > maxChars )
	{
		name = name.substring( 0, maxChars - 3 ) + "...";
	}

	tft.fillRect( textLeft, 0, tft.width() - textLeft, STATUS_BAR_HEIGHT, HX8357_BLACK );

	tft.setTextSize( STATUS_TEXT_SIZE );
	tft.setTextColor( HX8357_WHITE );
	tft.setCursor( textRight - (int16_t)name.length() * charWidth,
		( STATUS_BAR_HEIGHT - FONT_HEIGHT * STATUS_TEXT_SIZE ) / 2 );
	tft.print( name );

	drawSignalIcon( tft, iconX, iconY, bars );
}

void drawIpAddress( Adafruit_HX8357 &tft, int16_t y, bool forceRedraw )
{
	static String lastAddress;

	const bool connected = ( WiFi.status() == WL_CONNECTED );
	const String address = connected ? WiFi.localIP().toString() : String( "not connected" );

	if ( !forceRedraw && address == lastAddress )
	{
		return;
	}
	lastAddress = address;

	// The padding and the black text background overwrite a longer previous address
	tft.setTextSize( INFO_TEXT_SIZE );
	tft.setTextColor( HX8357_WHITE, HX8357_BLACK );
	tft.setCursor( INFO_MARGIN, y );
	tft.printf( "IP Address  : %-15s", address.c_str() );
}
