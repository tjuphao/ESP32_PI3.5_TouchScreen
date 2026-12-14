/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Read in background     */
/*******************************************************/

#ifndef ROOM_SENSORS_H
#define ROOM_SENSORS_H

struct RoomReadings
{
	bool isMeasured;    // False until the sensors were read for the first time
	bool climateFound;  // True when the HTU21D answers
	float celsius;
	float humidity;     // Relative humidity in percent
	bool lightFound;    // True when the BH1750 answers
	float lux;
};

// Starts the I2C bus for the HTU21D and BH1750 sensors.
void beginRoomSensors();

// Reads the sensors every SENSOR_INTERVAL_MS in the background and prints the values on the
// serial port. A sensor that does not answer is tried again. Call beginRoomSensors() first.
void startRoomSensorTask();

// Returns the newest values without waiting for the sensors.
RoomReadings getRoomReadings();

#endif // ROOM_SENSORS_H
