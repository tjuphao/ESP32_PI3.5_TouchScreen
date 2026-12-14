/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef CHIP_INFORMATION_H
#define CHIP_INFORMATION_H

#include <Adafruit_HX8357.h>

// Shows the chip, flash and memory information on the display and the serial port.
// Call Serial.begin() and tft.begin() first.
void printChipInfo( Adafruit_HX8357 &tft );

#endif // CHIP_INFORMATION_H
