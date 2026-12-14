/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef GUI_STYLE_H
#define GUI_STYLE_H

#include <lvgl.h>

// Dark theme with high contrast
#define GUI_COLOR_BACKGROUND  lv_color_hex( 0x0B0F14 )
#define GUI_COLOR_CARD        lv_color_hex( 0x1B232D )
#define GUI_COLOR_TEXT        lv_color_hex( 0xFFFFFF )
#define GUI_COLOR_LABEL       lv_color_hex( 0xA9B7C6 )
#define GUI_COLOR_ACCENT      lv_color_hex( 0x29B6F6 )
#define GUI_COLOR_GOOD        lv_color_hex( 0x4CD964 )
#define GUI_COLOR_WARNING     lv_color_hex( 0xFFB300 )
#define GUI_COLOR_DISABLED    lv_color_hex( 0x55606C )

#define GUI_GAP  8  // Space around and between the cards in pixels

// Creates a rounded box.
lv_obj_t *createCard( lv_obj_t *parent, int32_t x, int32_t y, int32_t width, int32_t height );

// Creates an empty text with this font and color, aligned in its parent.
lv_obj_t *createText( lv_obj_t *parent, const lv_font_t *font, lv_color_t color, lv_align_t align, int32_t x, int32_t y );

// Changes a text only when it is different, so unchanged values are not drawn again.
void setText( lv_obj_t *label, const char *text );

#endif // GUI_STYLE_H
