/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Move to system folder  */
/* 0.3      2026-12-13 tjuphao  Leave room for status  */
/* 0.4      2026-12-13 tjuphao  Show used flash        */
/* 0.5      2026-12-13 tjuphao  Merge memory lines     */
/* 0.6      2026-12-13 tjuphao  Move drawing to LVGL   */
/*******************************************************/

#include "chip_information.h"

#include <Arduino.h>
#include <esp_chip_info.h>
#include <esp_heap_caps.h>
#include <esp_ota_ops.h>
#include <esp_system.h>
#include <esp_timer.h>

#include "version.h"

static void writeFirmware( char *text, size_t size )
{
	snprintf( text, size, "%s", SW_VERSION );
}

static void writeChip( char *text, size_t size )
{
	esp_chip_info_t info;
	esp_chip_info( &info );
	snprintf( text, size, "%s, rev %u.%u", ESP.getChipModel(), info.full_revision / 100, info.full_revision % 100 );
}

static void writeCpu( char *text, size_t size )
{
	esp_chip_info_t info;
	esp_chip_info( &info );
	snprintf( text, size, "%u cores, %u MHz", info.cores, ESP.getCpuFreqMHz() );
}

static void writeFlash( char *text, size_t size )
{
	static const uint32_t sizeKb = ESP.getFlashChipSize() / 1024;
	static const uint32_t speedMhz = ESP.getFlashChipSpeed() / 1000000;
	snprintf( text, size, "%u KB, %u MHz", sizeKb, speedMhz );
}

// Size of the firmware and of the flash partition that holds it
static void writeFlashUsed( char *text, size_t size )
{
	// Reading the size checks the whole firmware image, so do it only once
	static const uint32_t usedBytes = ESP.getSketchSize();
	const esp_partition_t *partition = esp_ota_get_running_partition();

	if ( usedBytes == 0 || partition == NULL )
	{
		snprintf( text, size, "unknown" );
		return;
	}
	snprintf( text, size, "%u of %u KB (%u%%)", usedBytes / 1024, partition->size / 1024,
		(uint32_t)( 100ULL * usedBytes / partition->size ) );
}

static void writePsram( char *text, size_t size )
{
	if ( !psramFound() )
	{
		snprintf( text, size, "not detected" );
		return;
	}
	snprintf( text, size, "%u of %u KB free", ESP.getFreePsram() / 1024, ESP.getPsramSize() / 1024 );
}

static void writeFreeHeap( char *text, size_t size )
{
	const uint32_t freeBytes = heap_caps_get_free_size( MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT );
	const uint32_t totalBytes = heap_caps_get_total_size( MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT );
	snprintf( text, size, "%u of %u KB", freeBytes / 1024, totalBytes / 1024 );
}

// Lowest free heap since the start
static void writeMinimumHeap( char *text, size_t size )
{
	const uint32_t minimumBytes = heap_caps_get_minimum_free_size( MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT );
	snprintf( text, size, "%u KB", minimumBytes / 1024 );
}

static void writeMacAddress( char *text, size_t size )
{
	uint8_t mac[6] = {};
	esp_read_mac( mac, ESP_MAC_WIFI_STA );
	snprintf( text, size, "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5] );
}

static void writeSdk( char *text, size_t size )
{
	snprintf( text, size, "ESP-IDF %s, Arduino %d.%d.%d", ESP.getSdkVersion(),
		ESP_ARDUINO_VERSION_MAJOR, ESP_ARDUINO_VERSION_MINOR, ESP_ARDUINO_VERSION_PATCH );
}

static void writeUptime( char *text, size_t size )
{
	const uint32_t seconds = esp_timer_get_time() / 1000000;
	snprintf( text, size, "%u d %02u:%02u:%02u", seconds / 86400, seconds / 3600 % 24, seconds / 60 % 60, seconds % 60 );
}

const ChipInfoLine chipInfoLines[CHIP_INFO_LINE_COUNT] = {
	{ "Firmware", writeFirmware },
	{ "Chip", writeChip },
	{ "CPU", writeCpu },
	{ "Flash", writeFlash },
	{ "Flash used", writeFlashUsed },
	{ "PSRAM", writePsram },
	{ "Free heap", writeFreeHeap },
	{ "Lowest heap", writeMinimumHeap },
	{ "MAC", writeMacAddress },
	{ "SDK", writeSdk },
	{ "Uptime", writeUptime }
};

void printChipInfo()
{
	char text[CHIP_INFO_TEXT_SIZE];

	for ( const ChipInfoLine &line : chipInfoLines )
	{
		line.write( text, sizeof( text ) );
		Serial.printf( "%-12s: %s\n", line.name, text );
	}
}
