/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef GUI_WORLD_CLOCK_H
#define GUI_WORLD_CLOCK_H

#include <lvgl.h>

// World clock page: local time and the cities in clock/world_clock.cpp.
void createWorldClock( lv_obj_t *page );

// Shows the current times, dates and parts of the day.
void updateWorldClock();

#endif // GUI_WORLD_CLOCK_H
