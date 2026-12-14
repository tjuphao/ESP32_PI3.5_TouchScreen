/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show seconds           */
/*******************************************************/

#include "gui_dashboard.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#include "gui_style.h"
#include "gui_time_text.h"
#include "main/main_const.h"
#include "sensor/room_sensors.h"
#include "wifi/network_clock.h"
#include "wifi/signal_icon.h"
#include "wifi/wifi_status.h"

#define NETWORK_LINE_HEIGHT  28
#define NETWORK_VALUE_X      56

struct SensorCard
{
	lv_obj_t *value;
	lv_obj_t *detail;
};

static lv_obj_t *timeText;
static lv_obj_t *dateText;

static lv_obj_t *signalIcon;
static lv_obj_t *statusText;
static lv_obj_t *ssidText;
static lv_obj_t *rssiText;
static lv_obj_t *ipText;

static SensorCard temperatureCard;
static SensorCard humidityCard;
static SensorCard lightCard;

// Pixels of the signal icon, RGB565
static uint16_t iconPixels[SIGNAL_ICON_WIDTH * SIGNAL_ICON_HEIGHT] __attribute__( ( aligned( 4 ) ) );

// Draws the icon from signal_icon.h. Bars above the signal strength are gray.
static void drawSignalIcon( int bars )
{
	// Number of icon columns that contain the first 0 to 4 bars
	static const uint8_t filledColumns[] = { 0, 4, 9, 13, SIGNAL_ICON_WIDTH };
	const int bytesPerRow = ( SIGNAL_ICON_WIDTH + 7 ) / 8;
	const uint8_t *bitmap = ( bars == 0 ) ? signalOffIconBitmap : signalIconBitmap;

	const uint16_t backgroundColor = lv_color_to_u16( GUI_COLOR_CARD );
	const uint16_t filledColor = lv_color_to_u16( GUI_COLOR_GOOD );
	const uint16_t emptyColor = lv_color_to_u16( GUI_COLOR_DISABLED );
	const uint16_t offColor = lv_color_to_u16( GUI_COLOR_WARNING );

	for ( int row = 0; row < SIGNAL_ICON_HEIGHT; row++ )
	{
		for ( int column = 0; column < SIGNAL_ICON_WIDTH; column++ )
		{
			uint16_t color = backgroundColor;
			if ( bitmap[row * bytesPerRow + column / 8] & ( 0x80 >> ( column % 8 ) ) )
			{
				color = ( bars == 0 ) ? offColor : ( column < filledColumns[bars] ) ? filledColor : emptyColor;
			}
			iconPixels[row * SIGNAL_ICON_WIDTH + column] = color;
		}
	}
	lv_obj_invalidate( signalIcon );
}

static void createTimeCard( lv_obj_t *page, int32_t x, int32_t y, int32_t width, int32_t height )
{
	lv_obj_t *card = createCard( page, x, y, width, height );
	timeText = createTimeText( card, &lv_font_montserrat_44, GUI_COLOR_TEXT );
	lv_obj_align( timeText, LV_ALIGN_TOP_MID, 0, 10 );
	dateText = createText( card, &lv_font_montserrat_16, GUI_COLOR_ACCENT, LV_ALIGN_BOTTOM_MID, 0, -4 );
}

static lv_obj_t *createNetworkLine( lv_obj_t *card, int line, const char *name, int32_t valueWidth )
{
	const int32_t y = line * NETWORK_LINE_HEIGHT;

	lv_obj_t *label = createText( card, &lv_font_montserrat_16, GUI_COLOR_LABEL, LV_ALIGN_TOP_LEFT, 0, y );
	lv_label_set_text( label, name );

	// Long network names end with "..."
	lv_obj_t *value = createText( card, &lv_font_montserrat_16, GUI_COLOR_TEXT, LV_ALIGN_TOP_LEFT, NETWORK_VALUE_X, y );
	lv_label_set_long_mode( value, LV_LABEL_LONG_MODE_DOTS );
	lv_obj_set_size( value, valueWidth, lv_font_get_line_height( &lv_font_montserrat_16 ) );
	return value;
}

static void createNetworkCard( lv_obj_t *page, int32_t x, int32_t y, int32_t width, int32_t height )
{
	lv_obj_t *card = createCard( page, x, y, width, height );
	const int32_t valueWidth = width - 2 * lv_obj_get_style_pad_left( card, LV_PART_MAIN ) - NETWORK_VALUE_X;

	statusText = createNetworkLine( card, 0, "WiFi", valueWidth - SIGNAL_ICON_WIDTH );
	ssidText = createNetworkLine( card, 1, "SSID", valueWidth );
	rssiText = createNetworkLine( card, 2, "RSSI", valueWidth );
	ipText = createNetworkLine( card, 3, "IP", valueWidth );

	signalIcon = lv_canvas_create( card );
	lv_canvas_set_buffer( signalIcon, iconPixels, SIGNAL_ICON_WIDTH, SIGNAL_ICON_HEIGHT, LV_COLOR_FORMAT_RGB565 );
	lv_obj_align( signalIcon, LV_ALIGN_TOP_RIGHT, 0, 0 );
}

static SensorCard createSensorCard( lv_obj_t *page, const char *name, int32_t x, int32_t y, int32_t width, int32_t height )
{
	lv_obj_t *card = createCard( page, x, y, width, height );
	SensorCard result;

	lv_obj_t *label = createText( card, &lv_font_montserrat_16, GUI_COLOR_LABEL, LV_ALIGN_TOP_MID, 0, 0 );
	lv_label_set_text( label, name );
	result.value = createText( card, &lv_font_montserrat_28, GUI_COLOR_TEXT, LV_ALIGN_CENTER, 0, 0 );
	result.detail = createText( card, &lv_font_montserrat_16, GUI_COLOR_ACCENT, LV_ALIGN_BOTTOM_MID, 0, 0 );
	return result;
}

void createDashboard( lv_obj_t *page )
{
	lv_obj_update_layout( page );
	const int32_t width = lv_obj_get_content_width( page );
	const int32_t height = lv_obj_get_content_height( page );
	const int32_t cardHeight = ( height - GUI_GAP ) / 2;
	const int32_t halfWidth = ( width - GUI_GAP ) / 2;
	const int32_t thirdWidth = ( width - 2 * GUI_GAP ) / 3;
	const int32_t secondRowY = cardHeight + GUI_GAP;

	createTimeCard( page, 0, 0, halfWidth, cardHeight );
	createNetworkCard( page, halfWidth + GUI_GAP, 0, halfWidth, cardHeight );

	temperatureCard = createSensorCard( page, "Temperature", 0, secondRowY, thirdWidth, cardHeight );
	humidityCard = createSensorCard( page, "Humidity", thirdWidth + GUI_GAP, secondRowY, thirdWidth, cardHeight );
	lightCard = createSensorCard( page, "Light", 2 * ( thirdWidth + GUI_GAP ), secondRowY, thirdWidth, cardHeight );
}

void updateDashboardTime()
{
	struct tm localTime;
	char text[32];

	if ( !readNetworkClock( localTime ) )
	{
		setText( dateText, "Waiting for the time" );
		return;
	}
	strftime( text, sizeof( text ), TIME_FORMAT, &localTime );
	setTimeText( timeText, text );
	strftime( text, sizeof( text ), DATE_FORMAT, &localTime );
	setText( dateText, text );
}

static void updateNetwork()
{
	static int lastBars = -1;
	static char lastSsid[sizeof( WifiInfo::ssid )] = "";
	WifiInfo info;
	char text[16];

	readWifiInfo( info );

	if ( info.bars != lastBars )
	{
		lastBars = info.bars;
		drawSignalIcon( info.bars );
		lv_obj_set_style_text_color( statusText, info.connected ? GUI_COLOR_GOOD : GUI_COLOR_WARNING, 0 );
	}

	snprintf( text, sizeof( text ), "%d dBm", info.rssi );
	setText( statusText, info.connected ? "Connected" : "Connecting" );
	setText( rssiText, info.connected ? text : "-" );
	setText( ipText, info.connected ? info.ipAddress : "-" );

	// LVGL shortens the text of a long name, so compare with the full name
	const char *ssid = info.connected ? info.ssid : "-";
	if ( strcmp( ssid, lastSsid ) != 0 )
	{
		strlcpy( lastSsid, ssid, sizeof( lastSsid ) );
		lv_label_set_text( ssidText, ssid );
	}
}

static void updateSensors()
{
	const RoomReadings readings = getRoomReadings();
	const char *missing = readings.isMeasured ? "Not found" : "Measuring";
	char text[24];

	if ( readings.climateFound )
	{
		snprintf( text, sizeof( text ), "%.1f °C", readings.celsius );
		setText( temperatureCard.value, text );
		snprintf( text, sizeof( text ), "%.1f °F", readings.celsius * 1.8f + 32.0f );
		setText( temperatureCard.detail, text );
		snprintf( text, sizeof( text ), "%.1f %%", readings.humidity );
		setText( humidityCard.value, text );
		setText( humidityCard.detail, "relative" );
	}
	else
	{
		setText( temperatureCard.value, "--" );
		setText( temperatureCard.detail, missing );
		setText( humidityCard.value, "--" );
		setText( humidityCard.detail, missing );
	}

	if ( readings.lightFound )
	{
		snprintf( text, sizeof( text ), "%.0f", readings.lux );
		setText( lightCard.value, text );
		setText( lightCard.detail, "lux" );
	}
	else
	{
		setText( lightCard.value, "--" );
		setText( lightCard.detail, missing );
	}
}

void updateDashboard()
{
	updateNetwork();
	updateSensors();
}
