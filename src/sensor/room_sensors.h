/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef ROOM_SENSORS_H
#define ROOM_SENSORS_H

#include <Adafruit_HX8357.h>

// Starts the I2C bus for the HTU21D and BH1750 sensors.
void beginRoomSensors();

// Reads the sensors and shows temperature, humidity and light in three lines from y.
// Also prints the values on the serial port. Takes about 0.1 seconds.
// A sensor that does not answer is shown as "not found" and tried again on the next call.
void drawRoomSensors( Adafruit_HX8357 &tft, int16_t y );

#endif // ROOM_SENSORS_H
