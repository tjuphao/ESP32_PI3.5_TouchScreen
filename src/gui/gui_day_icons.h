/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef GUI_DAY_ICONS_H
#define GUI_DAY_ICONS_H

#include <lvgl.h>

#include "clock/world_clock.h"

#define DAY_ICON_SIZE  32  // Width and height in pixels

// Rising sun, full sun, setting sun and moon, in the order of DayPeriod
extern const lv_image_dsc_t dayIcons[PERIOD_COUNT];

#endif // GUI_DAY_ICONS_H
