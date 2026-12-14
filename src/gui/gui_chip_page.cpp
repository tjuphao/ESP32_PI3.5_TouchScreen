/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#include "gui_chip_page.h"

#include "gui_style.h"
#include "system/chip_information.h"
#include "touch/touch_test.h"

#define LINE_HEIGHT  22
#define VALUE_X      120

#define BUTTON_WIDTH   110
#define BUTTON_HEIGHT  44

static lv_obj_t *valueTexts[CHIP_INFO_LINE_COUNT];

static void onTouchTestClicked( lv_event_t * )
{
	requestTouchTest();
}

void createChipPage( lv_obj_t *page )
{
	lv_obj_t *card = createCard( page, 0, 0, lv_pct( 100 ), lv_pct( 100 ) );

	for ( int i = 0; i < CHIP_INFO_LINE_COUNT; i++ )
	{
		const int32_t y = i * LINE_HEIGHT;

		lv_obj_t *label = createText( card, &lv_font_montserrat_16, GUI_COLOR_LABEL, LV_ALIGN_TOP_LEFT, 0, y );
		lv_label_set_text( label, chipInfoLines[i].name );
		valueTexts[i] = createText( card, &lv_font_montserrat_16, GUI_COLOR_TEXT, LV_ALIGN_TOP_LEFT, VALUE_X, y );
	}

	lv_obj_t *button = lv_button_create( card );
	lv_obj_set_size( button, BUTTON_WIDTH, BUTTON_HEIGHT );
	lv_obj_align( button, LV_ALIGN_RIGHT_MID, 0, 0 );
	lv_obj_add_event_cb( button, onTouchTestClicked, LV_EVENT_CLICKED, NULL );
	lv_obj_t *buttonText = createText( button, &lv_font_montserrat_16, GUI_COLOR_BACKGROUND, LV_ALIGN_CENTER, 0, 0 );
	lv_label_set_text( buttonText, "Touch test" );
}

void updateChipPage()
{
	char text[CHIP_INFO_TEXT_SIZE];

	for ( int i = 0; i < CHIP_INFO_LINE_COUNT; i++ )
	{
		chipInfoLines[i].write( text, sizeof( text ) );
		setText( valueTexts[i], text );
	}
}
