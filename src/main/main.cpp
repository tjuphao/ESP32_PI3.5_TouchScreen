/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_HX8357.h>
#include <SPI.h>

#include "main_const.h"

// Hardware SPI. The pins are set in setup().
Adafruit_HX8357 tft = Adafruit_HX8357( &SPI, TFT_CS, TFT_DC, TFT_RST );

// Prints text in the center of the screen.
void printCentered( const char *text, uint8_t size, uint16_t color )
{
	int16_t x1, y1;
	uint16_t w, h;

	tft.setTextSize( size );
	tft.setTextColor( color );
	tft.getTextBounds( text, 0, 0, &x1, &y1, &w, &h );
	tft.setCursor( ( tft.width() - w ) / 2, ( tft.height() - h ) / 2 );
	tft.print( text );
}

void setup()
{
	Serial.begin( SERIAL_SPEED );

	// The touch controller is not used yet. Keep it off the shared SPI bus.
	pinMode( TOUCH_CS, OUTPUT );
	digitalWrite( TOUCH_CS, HIGH );

	SPI.begin( TFT_SCLK, TFT_MISO, TFT_MOSI, TFT_CS );
	tft.begin( TFT_SPI_SPEED_HZ );
	tft.setRotation( TFT_ROTATION );

	tft.fillScreen( HX8357_BLACK );
	printCentered( HELLO_TEXT, HELLO_TEXT_SIZE, HX8357_WHITE );

	Serial.println( HELLO_TEXT );
}

void loop()
{
}
