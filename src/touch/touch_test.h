/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Add exit button        */
/* 0.3      2026-12-13 tjuphao  Add isTouchTestOpen    */
/*******************************************************/

#ifndef TOUCH_TEST_H
#define TOUCH_TEST_H

#include <Adafruit_HX8357.h>

// Starts the touch controller and loads the saved calibration.
void beginTouchTest();

// Shows at the bottom of the screen if the touch test can be opened.
void drawTouchTestHint( Adafruit_HX8357 &tft );

// Draws where the screen is touched and shows the coordinates.
// The first touch opens the test screen. Call this in loop().
// Returns true when the test was closed and the screen must be drawn again.
bool updateTouchTest( Adafruit_HX8357 &tft );

// Returns true while the touch test covers the start screen.
bool isTouchTestOpen();

#endif // TOUCH_TEST_H
