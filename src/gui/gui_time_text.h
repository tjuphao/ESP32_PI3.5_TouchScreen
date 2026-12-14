/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef GUI_TIME_TEXT_H
#define GUI_TIME_TEXT_H

#include <lvgl.h>

// Creates a time display for HH:MM:SS. Each character has a fixed place, so the text does not
// move when the seconds change. Use lv_obj_align() to place it.
lv_obj_t *createTimeText( lv_obj_t *parent, const lv_font_t *font, lv_color_t color );

// Shows a time of 8 characters. Only the characters that changed are drawn again.
void setTimeText( lv_obj_t *timeText, const char *text );

#endif // GUI_TIME_TEXT_H
