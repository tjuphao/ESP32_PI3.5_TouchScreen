/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Show seconds           */
/*******************************************************/

#ifndef GUI_DASHBOARD_H
#define GUI_DASHBOARD_H

#include <lvgl.h>

// Page 1: time, date, WiFi and room sensors.
void createDashboard( lv_obj_t *page );

// Shows the current time and date.
void updateDashboardTime();

// Shows the newest WiFi and sensor values. Does not wait for the sensors or the network.
void updateDashboard();

#endif // GUI_DASHBOARD_H
