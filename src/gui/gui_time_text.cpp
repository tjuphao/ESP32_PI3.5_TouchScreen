/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#include "gui_time_text.h"

#include "gui_style.h"

static const char emptyTime[] = "--:--:--";

// Returns the width of the widest digit.
static int32_t getDigitWidth( const lv_font_t *font )
{
	int32_t width = 0;
	for ( char digit = '0'; digit <= '9'; digit++ )
	{
		width = LV_MAX( width, (int32_t)lv_font_get_glyph_width( font, digit, 0 ) );
	}
	return width;
}

lv_obj_t *createTimeText( lv_obj_t *parent, const lv_font_t *font, lv_color_t color )
{
	const int32_t digitWidth = getDigitWidth( font );
	const int32_t colonWidth = lv_font_get_glyph_width( font, ':', 0 );
	const int32_t height = lv_font_get_line_height( font );

	lv_obj_t *timeText = lv_obj_create( parent );
	lv_obj_remove_style_all( timeText );
	lv_obj_remove_flag( timeText, LV_OBJ_FLAG_SCROLLABLE );

	int32_t x = 0;
	for ( const char *character = emptyTime; *character != '\0'; character++ )
	{
		const int32_t width = ( *character == ':' ) ? colonWidth : digitWidth;

		lv_obj_t *label = createText( timeText, font, color, LV_ALIGN_TOP_LEFT, x, 0 );
		lv_obj_set_size( label, width, height );
		lv_obj_set_style_text_align( label, LV_TEXT_ALIGN_CENTER, 0 );
		lv_label_set_long_mode( label, LV_LABEL_LONG_MODE_CLIP );
		x += width;
	}
	lv_obj_set_size( timeText, x, height );

	setTimeText( timeText, emptyTime );
	return timeText;
}

void setTimeText( lv_obj_t *timeText, const char *text )
{
	const uint32_t count = lv_obj_get_child_count( timeText );
	for ( uint32_t i = 0; i < count && text[i] != '\0'; i++ )
	{
		const char character[] = { text[i], '\0' };
		setText( lv_obj_get_child( timeText, i ), character );
	}
}
