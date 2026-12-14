/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Move to system folder  */
/* 0.3      2026-12-13 tjuphao  Leave room for status  */
/* 0.4      2026-12-13 tjuphao  Show used flash        */
/* 0.5      2026-12-13 tjuphao  Merge memory lines     */
/*******************************************************/

#include "chip_information.h"

#include <Arduino.h>
#include <esp_ota_ops.h>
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

// Prints the size of the firmware and of the flash partition that holds it.
static void printFlashUsed( Adafruit_HX8357 &tft )
{
	// Reading the size checks the whole firmware image, so do it only once
	static const uint32_t usedBytes = ESP.getSketchSize();
	const esp_partition_t *partition = esp_ota_get_running_partition();

	if ( usedBytes == 0 || partition == NULL )
	{
		printLine( tft, "Flash Used  : unknown" );
		return;
	}
	printLine( tft, "Flash Used  : %u of %u KB (%u%%)", usedBytes / 1024, partition->size / 1024,
		(uint32_t)( 100ULL * usedBytes / partition->size ) );
}

int16_t printChipInfo( Adafruit_HX8357 &tft )
{
	tft.fillScreen( HX8357_BLACK );
	tft.setTextColor( HX8357_WHITE );
	tft.setTextSize( INFO_TEXT_SIZE );
	tft.setCursor( INFO_MARGIN, STATUS_BAR_HEIGHT + INFO_MARGIN );

	printLine( tft, "Chip Model  : %s", ESP.getChipModel() );
	printLine( tft, "CPU Freq    : %u MHz", ESP.getCpuFreqMHz() );
	printLine( tft, "Flash Size  : %u KB", ESP.getFlashChipSize() / 1024 );
	printFlashUsed( tft );
	printLine( tft, "Free Heap   : %u of %u KB", ESP.getFreeHeap() / 1024, ESP.getHeapSize() / 1024 );
	if ( psramFound() )
	{
		printLine( tft, "Free PSRAM  : %u of %u KB", ESP.getFreePsram() / 1024, ESP.getPsramSize() / 1024 );
	}
	else
	{
		printLine( tft, "PSRAM       : not detected" );
	}

	return tft.getCursorY();
}
