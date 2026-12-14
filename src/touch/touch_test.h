/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Add exit button        */
/* 0.3      2026-12-13 tjuphao  Add isTouchTestOpen    */
/* 0.4      2026-12-13 tjuphao  Open from LVGL page    */
/*******************************************************/

#ifndef TOUCH_TEST_H
#define TOUCH_TEST_H

#include <Adafruit_HX8357.h>

// Starts the touch controller and loads the saved calibration.
// Returns false when the touch controller does not answer.
bool beginTouchTest();

// Opens the test screen on the next call of updateTouchTest().
void requestTouchTest();

// Draws where the screen is touched and shows the coordinates.
// The BOOT button starts the calibration and then opens the test. Call this in loop().
// Returns true when the test was closed and the screen must be drawn again.
bool updateTouchTest( Adafruit_HX8357 &tft );

// Returns true while the touch test uses the display.
bool isTouchTestOpen();

#endif // TOUCH_TEST_H
