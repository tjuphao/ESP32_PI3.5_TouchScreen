/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Move to system folder  */
/* 0.3      2026-12-13 tjuphao  Leave room for status  */
/*******************************************************/

#include "chip_information.h"

#include <Arduino.h>
#include <stdarg.h>

#include "main/main_const.h"

// Prints one formatted line on the display and the serial port.
static void printLine( Adafruit_HX8357 &tft, const char *format, ... )
{
	char line[64];
	va_list args;

	va_start( args, format );
	vsnprintf( line, sizeof( line ), format, args );
	va_end( args );

	Serial.println( line );

	tft.setCursor( INFO_MARGIN, tft.getCursorY() );
	tft.println( line );
	tft.setCursor( INFO_MARGIN, tft.getCursorY() + INFO_LINE_GAP );
}

void printChipInfo( Adafruit_HX8357 &tft )
{
	tft.fillScreen( HX8357_BLACK );
	tft.setTextColor( HX8357_WHITE );
	tft.setTextSize( INFO_TEXT_SIZE );
	tft.setCursor( INFO_MARGIN, STATUS_BAR_HEIGHT + INFO_MARGIN );

	printLine( tft, "Chip Model  : %s", ESP.getChipModel() );
	printLine( tft, "CPU Freq    : %u MHz", ESP.getCpuFreqMHz() );
	printLine( tft, "Flash Size  : %u KB", ESP.getFlashChipSize() / 1024 );
	printLine( tft, "Total Heap  : %u KB", ESP.getHeapSize() / 1024 );
	printLine( tft, "Free Heap   : %u KB", ESP.getFreeHeap() / 1024 );
	printLine( tft, "PSRAM Size  : %u KB", ESP.getPsramSize() / 1024 );
	printLine( tft, "Free PSRAM  : %u KB", ESP.getFreePsram() / 1024 );
	printLine( tft, psramFound() ? "PSRAM detected!" : "PSRAM not detected." );
}
