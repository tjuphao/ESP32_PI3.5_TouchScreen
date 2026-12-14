/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show seconds           */
/*******************************************************/

#ifndef LV_CONF_H
#define LV_CONF_H

// LVGL settings that differ from the defaults. All options and their defaults are in
// lv_conf_template.h in the LVGL library.

#define LV_COLOR_DEPTH  16  // RGB565, as used by the HX8357D

// Use the ESP32 heap instead of a fixed memory pool
#define LV_USE_STDLIB_MALLOC   LV_STDLIB_CLIB
#define LV_USE_STDLIB_STRING   LV_STDLIB_CLIB
#define LV_USE_STDLIB_SPRINTF  LV_STDLIB_CLIB

#define LV_DEF_REFR_PERIOD  33  // Milliseconds between screen updates and touch readings

// Fonts. Each size uses flash, so enable only what is needed.
#define LV_FONT_MONTSERRAT_14  1
#define LV_FONT_MONTSERRAT_16  1
#define LV_FONT_MONTSERRAT_20  1
#define LV_FONT_MONTSERRAT_28  1
#define LV_FONT_MONTSERRAT_44  1
#define LV_FONT_DEFAULT        &lv_font_montserrat_16

#define LV_USE_THEME_DEFAULT   1
#define LV_THEME_DEFAULT_DARK  1
#define LV_USE_THEME_SIMPLE    0
#define LV_USE_THEME_MONO      0

// Widgets that are not used, to save flash. Set to 1 to use one.
#define LV_USE_ANIMIMG      0
#define LV_USE_CALENDAR     0
#define LV_USE_CHART        0
#define LV_USE_IMAGEBUTTON  0
#define LV_USE_KEYBOARD     0
#define LV_USE_LED          0
#define LV_USE_LIST         0
#define LV_USE_MENU         0
#define LV_USE_MSGBOX       0
#define LV_USE_SCALE        0
#define LV_USE_SPAN         0
#define LV_USE_SPINBOX      0
#define LV_USE_SPINNER      0
#define LV_USE_TABLE        0
#define LV_USE_TILEVIEW     0
#define LV_USE_WIN          0

#define LV_BUILD_EXAMPLES  0
#define LV_BUILD_DEMOS     0

#endif // LV_CONF_H
