/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef TOUCH_CALIBRATION_H
#define TOUCH_CALIBRATION_H

#include <Adafruit_HX8357.h>

// Uses the calibration saved on the board. Returns false when none is saved,
// then the TOUCH_RAW_... values in main_const.h are used.
bool loadTouchCalibration();

// Shows crosshairs to touch, then uses and saves the new calibration.
// Draws below the status bar and waits until the calibration is finished.
// Returns false and keeps the old calibration when it failed or timed out.
bool runTouchCalibration( Adafruit_HX8357 &tft );

#endif // TOUCH_CALIBRATION_H
