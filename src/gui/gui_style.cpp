/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#include "gui_style.h"

#include <string.h>

#define CARD_PADDING  10
#define CARD_RADIUS   10

lv_obj_t *createCard( lv_obj_t *parent, int32_t x, int32_t y, int32_t width, int32_t height )
{
	lv_obj_t *card = lv_obj_create( parent );
	lv_obj_set_pos( card, x, y );
	lv_obj_set_size( card, width, height );
	lv_obj_set_style_bg_color( card, GUI_COLOR_CARD, 0 );
	lv_obj_set_style_border_width( card, 0, 0 );
	lv_obj_set_style_radius( card, CARD_RADIUS, 0 );
	lv_obj_set_style_pad_all( card, CARD_PADDING, 0 );
	lv_obj_remove_flag( card, LV_OBJ_FLAG_SCROLLABLE );
	return card;
}

lv_obj_t *createText( lv_obj_t *parent, const lv_font_t *font, lv_color_t color, lv_align_t align, int32_t x, int32_t y )
{
	lv_obj_t *label = lv_label_create( parent );
	lv_obj_set_style_text_font( label, font, 0 );
	lv_obj_set_style_text_color( label, color, 0 );
	lv_obj_align( label, align, x, y );
	lv_label_set_text( label, "" );
	return label;
}

void setText( lv_obj_t *label, const char *text )
{
	if ( strcmp( lv_label_get_text( label ), text ) != 0 )
	{
		lv_label_set_text( label, text );
	}
}
