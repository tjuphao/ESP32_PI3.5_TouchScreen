/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show seconds           */
/*******************************************************/

#include "gui_world_clock.h"

#include <time.h>

#include "clock/world_clock.h"
#include "gui_day_icons.h"
#include "gui_style.h"
#include "gui_time_text.h"
#include "main/main_const.h"
#include "wifi/network_clock.h"

#define ROW_COUNT  3
#define TEXT_X     ( DAY_ICON_SIZE + 4 )

#define LOCAL_DATE_X  128

#define COLOR_MORNING    lv_color_hex( 0xFFD54F )
#define COLOR_AFTERNOON  lv_color_hex( 0xFFC107 )
#define COLOR_EVENING    lv_color_hex( 0xFF8A50 )
#define COLOR_NIGHT      lv_color_hex( 0x9FB8FF )

struct CityCard
{
	lv_obj_t *icon;
	lv_obj_t *time;
	lv_obj_t *date;
	lv_obj_t *period;
	int lastPeriod;
};

static CityCard localCard;
static CityCard cityCards[WORLD_CITY_COUNT];

static CityCard createCityCard( lv_obj_t *page, const char *name, const char *country, const lv_font_t *timeFont,
	int32_t x, int32_t y, int32_t width, int32_t height )
{
	lv_obj_t *card = createCard( page, x, y, width, height );
	CityCard result;

	result.icon = lv_image_create( card );
	lv_obj_align( result.icon, LV_ALIGN_LEFT_MID, 0, 0 );
	result.lastPeriod = -1;

	lv_obj_t *nameText = createText( card, &lv_font_montserrat_16, GUI_COLOR_TEXT, LV_ALIGN_TOP_LEFT, TEXT_X, -2 );
	lv_label_set_text( nameText, name );
	lv_obj_t *countryText = createText( card, &lv_font_montserrat_14, GUI_COLOR_LABEL, LV_ALIGN_LEFT_MID, TEXT_X, 2 );
	lv_label_set_text( countryText, country );
	result.period = createText( card, &lv_font_montserrat_14, GUI_COLOR_LABEL, LV_ALIGN_BOTTOM_LEFT, TEXT_X, 2 );

	result.date = createText( card, &lv_font_montserrat_14, GUI_COLOR_ACCENT, LV_ALIGN_TOP_RIGHT, 0, 0 );
	result.time = createTimeText( card, timeFont, GUI_COLOR_TEXT );
	lv_obj_align( result.time, LV_ALIGN_BOTTOM_RIGHT, 0, 0 );
	return result;
}

void createWorldClock( lv_obj_t *page )
{
	lv_obj_update_layout( page );
	const int32_t width = lv_obj_get_content_width( page );
	const int32_t rowHeight = ( lv_obj_get_content_height( page ) - ( ROW_COUNT - 1 ) * GUI_GAP ) / ROW_COUNT;
	const int32_t cardWidth = ( width - GUI_GAP ) / 2;

	// The time of the local card is larger, so its date is beside the part of the day
	localCard = createCityCard( page, LOCAL_CITY, LOCAL_COUNTRY " (local time)", &lv_font_montserrat_44, 0, 0, width, rowHeight );
	lv_obj_align( localCard.time, LV_ALIGN_RIGHT_MID, 0, 0 );
	lv_obj_align( localCard.date, LV_ALIGN_BOTTOM_LEFT, LOCAL_DATE_X, 2 );

	for ( int i = 0; i < WORLD_CITY_COUNT; i++ )
	{
		const int32_t x = ( i % 2 ) * ( cardWidth + GUI_GAP );
		const int32_t y = ( 1 + i / 2 ) * ( rowHeight + GUI_GAP );
		cityCards[i] = createCityCard( page, worldCities[i].name, worldCities[i].country, &lv_font_montserrat_20,
			x, y, cardWidth, rowHeight );
	}
}

static void showCityTime( CityCard &card, const struct tm &cityTime )
{
	static const char *const periodNames[PERIOD_COUNT] = { "Morning", "Afternoon", "Evening", "Night" };
	const lv_color_t periodColors[PERIOD_COUNT] = { COLOR_MORNING, COLOR_AFTERNOON, COLOR_EVENING, COLOR_NIGHT };
	char text[32];

	strftime( text, sizeof( text ), TIME_FORMAT, &cityTime );
	setTimeText( card.time, text );
	strftime( text, sizeof( text ), SHORT_DATE_FORMAT, &cityTime );
	setText( card.date, text );

	const DayPeriod period = getDayPeriod( cityTime.tm_hour );
	if ( period != card.lastPeriod )
	{
		card.lastPeriod = period;
		lv_image_set_src( card.icon, &dayIcons[period] );
		lv_obj_set_style_image_recolor( card.icon, periodColors[period], 0 );
		lv_obj_set_style_image_recolor_opa( card.icon, LV_OPA_COVER, 0 );
		lv_obj_set_style_text_color( card.period, periodColors[period], 0 );
		lv_label_set_text( card.period, periodNames[period] );
	}
}

void updateWorldClock()
{
	struct tm cityTime;

	if ( !readNetworkClock( cityTime ) )
	{
		return;
	}
	showCityTime( localCard, cityTime );

	const time_t now = time( NULL );
	for ( int i = 0; i < WORLD_CITY_COUNT; i++ )
	{
		getCityTime( worldCities[i], now, cityTime );
		showCityTime( cityCards[i], cityTime );
	}
}
