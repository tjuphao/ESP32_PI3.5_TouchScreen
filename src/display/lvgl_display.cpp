/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#include "lvgl_display.h"

#include <Arduino.h>
#include <esp_heap_caps.h>
#include <lvgl.h>

#include "touch/touch_screen.h"

// LVGL draws the screen in strips of this height. The Adafruit driver waits until a strip
// is sent (no DMA), so a second buffer would not make drawing faster.
#define DRAW_BUFFER_LINES  32

// The touch controller sends samples while the screen is touched.
// No samples for this time means released.
#define TOUCH_HOLD_TIME_MS  60

static Adafruit_HX8357 *display = NULL;

static uint32_t getTick()
{
	return millis();
}

// Sends one finished area to the display.
static void flushDisplay( lv_display_t *lvDisplay, const lv_area_t *area, uint8_t *pixels )
{
	const int32_t width = lv_area_get_width( area );
	const int32_t height = lv_area_get_height( area );

	display->startWrite();
	display->setAddrWindow( area->x1, area->y1, width, height );
	display->writePixels( (uint16_t *)pixels, width * height );
	display->endWrite();

	lv_display_flush_ready( lvDisplay );
}

// Gives LVGL the calibrated touch position.
static void readPointer( lv_indev_t *, lv_indev_data_t *data )
{
	static lv_point_t lastPoint = { 0, 0 };
	static uint32_t lastSampleMs = 0;
	static bool isPressed = false;

	TouchPoint point;
	if ( readTouch( *display, point ) )
	{
		lastPoint.x = point.x;
		lastPoint.y = point.y;
		lastSampleMs = millis();
		isPressed = true;
	}
	else if ( millis() - lastSampleMs >= TOUCH_HOLD_TIME_MS )
	{
		isPressed = false;
	}

	data->point = lastPoint;
	data->state = isPressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

bool beginLvgl( Adafruit_HX8357 &tft, bool touchFound )
{
	display = &tft;

	lv_init();
	lv_tick_set_cb( getTick );

	const size_t bufferSize = tft.width() * DRAW_BUFFER_LINES * sizeof( uint16_t );
	void *buffer = heap_caps_malloc( bufferSize, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT );
	lv_display_t *lvDisplay = lv_display_create( tft.width(), tft.height() );
	if ( buffer == NULL || lvDisplay == NULL )
	{
		return false;
	}
	lv_display_set_color_format( lvDisplay, LV_COLOR_FORMAT_RGB565 );
	lv_display_set_flush_cb( lvDisplay, flushDisplay );
	lv_display_set_buffers( lvDisplay, buffer, NULL, bufferSize, LV_DISPLAY_RENDER_MODE_PARTIAL );

	if ( touchFound )
	{
		lv_indev_t *pointer = lv_indev_create();
		if ( pointer == NULL )
		{
			return false;
		}
		lv_indev_set_type( pointer, LV_INDEV_TYPE_POINTER );
		lv_indev_set_read_cb( pointer, readPointer );
	}
	return true;
}

uint32_t updateLvgl()
{
	return lv_timer_handler();
}

void redrawLvgl()
{
	lv_obj_invalidate( lv_screen_active() );
}
