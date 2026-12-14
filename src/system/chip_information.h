/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Return next line       */
/*******************************************************/

#ifndef CHIP_INFORMATION_H
#define CHIP_INFORMATION_H

#include <Adafruit_HX8357.h>

// Shows the chip, flash and memory information on the display and the serial port.
// Returns the y position of the next free line.
// Call Serial.begin() and tft.begin() first.
int16_t printChipInfo( Adafruit_HX8357 &tft );

#endif // CHIP_INFORMATION_H
