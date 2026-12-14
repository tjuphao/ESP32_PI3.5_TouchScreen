/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Read in background     */
/*******************************************************/

#include "room_sensors.h"

#include <Adafruit_HTU21DF.h>
#include <Arduino.h>
#include <BH1750.h>
#include <Wire.h>

#include "main/main_const.h"

#define HTU21D_ADDRESS       0x40
#define BH1750_ADDRESS_LOW   0x23  // ADDR pin low or not connected
#define BH1750_ADDRESS_HIGH  0x5C  // ADDR pin high

#define SENSOR_TASK_STACK_SIZE  4096
#define SENSOR_TASK_PRIORITY    1
#define SENSOR_TASK_CORE        0  // The display uses core 1

static Adafruit_HTU21DF climateSensor;
static BH1750 lightSensor;
static bool climateReady = false;
static bool lightReady = false;

// Written by the sensor task, read by the display
static RoomReadings newestReadings = {};
static portMUX_TYPE readingsLock = portMUX_INITIALIZER_UNLOCKED;

static bool answers( uint8_t address )
{
	Wire.beginTransmission( address );
	return Wire.endTransmission() == 0;
}

// Reads degrees Celsius and relative humidity. Returns false when the sensor does not answer.
static bool readClimate( float &celsius, float &humidity )
{
	if ( !climateReady )
	{
		climateReady = answers( HTU21D_ADDRESS ) && climateSensor.begin( &Wire );
	}
	if ( climateReady )
	{
		celsius = climateSensor.readTemperature();
		humidity = climateSensor.readHumidity();
		climateReady = !isnan( celsius ) && !isnan( humidity );
	}
	if ( climateReady )
	{
		// The sensor can go slightly past the limits in very dry or damp air
		humidity = constrain( humidity, 0.0f, 100.0f );
	}
	return climateReady;
}

// Reads the light level in lux. Returns false when the sensor does not answer.
static bool readLight( float &lux )
{
	if ( !lightReady )
	{
		const uint8_t address = answers( BH1750_ADDRESS_LOW ) ? BH1750_ADDRESS_LOW : BH1750_ADDRESS_HIGH;

		lightReady = answers( address ) && lightSensor.begin( BH1750::CONTINUOUS_HIGH_RES_MODE, address, &Wire );
		// The first measurement takes up to 180 ms
		while ( lightReady && !lightSensor.measurementReady( true ) )
		{
			delay( 10 );
		}
	}
	if ( lightReady )
	{
		lux = lightSensor.readLightLevel();
		lightReady = ( lux >= 0 );
	}
	return lightReady;
}

void beginRoomSensors()
{
	Wire.begin( SENSOR_SDA, SENSOR_SCL );
}

static void runSensorTask( void * )
{
	for ( ;; )
	{
		RoomReadings readings = {};
		readings.climateFound = readClimate( readings.celsius, readings.humidity );
		readings.lightFound = readLight( readings.lux );
		readings.isMeasured = true;

		portENTER_CRITICAL( &readingsLock );
		newestReadings = readings;
		portEXIT_CRITICAL( &readingsLock );

		if ( readings.climateFound )
		{
			Serial.printf( "Temperature %.1f C, humidity %.1f %%\n", readings.celsius, readings.humidity );
		}
		else
		{
			Serial.println( "Temperature and humidity sensor not found" );
		}
		if ( readings.lightFound )
		{
			Serial.printf( "Light %.0f lux\n", readings.lux );
		}
		else
		{
			Serial.println( "Light sensor not found" );
		}

		delay( SENSOR_INTERVAL_MS );
	}
}

void startRoomSensorTask()
{
	if ( xTaskCreatePinnedToCore( runSensorTask, "room_sensors", SENSOR_TASK_STACK_SIZE, NULL,
		SENSOR_TASK_PRIORITY, NULL, SENSOR_TASK_CORE ) != pdPASS )
	{
		Serial.println( "Sensor task could not be started" );
	}
}

RoomReadings getRoomReadings()
{
	portENTER_CRITICAL( &readingsLock );
	const RoomReadings readings = newestReadings;
	portEXIT_CRITICAL( &readingsLock );
	return readings;
}
