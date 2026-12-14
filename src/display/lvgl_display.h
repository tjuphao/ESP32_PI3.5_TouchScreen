/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef LVGL_DISPLAY_H
#define LVGL_DISPLAY_H

#include <Adafruit_HX8357.h>

// Starts LVGL and connects it to the display, and to the touchscreen if touchFound is true.
// Call tft.begin() and tft.setRotation() first. Returns false when there is not enough memory.
bool beginLvgl( Adafruit_HX8357 &tft, bool touchFound );

// Runs the LVGL timers, touch input and drawing. Call this in loop().
// Returns the time in milliseconds until it needs to be called again.
uint32_t updateLvgl();

// Draws the whole screen again, after something else was drawn on the display.
void redrawLvgl();

#endif // LVGL_DISPLAY_H
