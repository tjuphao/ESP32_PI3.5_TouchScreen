/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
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

static Adafruit_HTU21DF climateSensor;
static BH1750 lightSensor;
static bool climateReady = false;
static bool lightReady = false;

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

// Shows one line. The padding and the black background overwrite the previous value.
static void drawValue( Adafruit_HX8357 &tft, int16_t y, const char *label, const char *value )
{
	tft.setTextSize( INFO_TEXT_SIZE );
	tft.setTextColor( HX8357_WHITE, HX8357_BLACK );
	tft.setCursor( INFO_MARGIN, y );
	tft.printf( "%-12s: %-18s", label, value );
}

void beginRoomSensors()
{
	Wire.begin( SENSOR_SDA, SENSOR_SCL );
}

void drawRoomSensors( Adafruit_HX8357 &tft, int16_t y )
{
	char temperatureText[20] = "not found";
	char humidityText[20] = "not found";
	char lightText[20] = "not found";
	float celsius = 0;
	float humidity = 0;
	float lux = 0;

	if ( readClimate( celsius, humidity ) )
	{
		snprintf( temperatureText, sizeof( temperatureText ), "%.1f C / %.1f F", celsius, celsius * 1.8f + 32.0f );
		snprintf( humidityText, sizeof( humidityText ), "%.1f %%", humidity );
	}
	if ( readLight( lux ) )
	{
		snprintf( lightText, sizeof( lightText ), "%.0f lux", lux );
	}

	drawValue( tft, y, "Temperature", temperatureText );
	drawValue( tft, y + INFO_LINE_HEIGHT, "Humidity", humidityText );
	drawValue( tft, y + 2 * INFO_LINE_HEIGHT, "Light", lightText );

	Serial.printf( "Temperature %s, humidity %s, light %s\n", temperatureText, humidityText, lightText );
}
