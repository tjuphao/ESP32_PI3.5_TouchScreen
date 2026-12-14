/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Add world clock page   */
/* 0.3      2026-12-13 tjuphao  Show seconds           */
/*******************************************************/

#include "gui.h"

#include <lvgl.h>

#include "gui_chip_page.h"
#include "gui_dashboard.h"
#include "gui_style.h"
#include "gui_world_clock.h"

#define TAB_BAR_HEIGHT  44

#define CLOCK_INTERVAL_MS      100  // Short, so the seconds change at a regular pace
#define DASHBOARD_INTERVAL_MS  500
#define CHIP_PAGE_INTERVAL_MS  1000

static lv_obj_t *addPage( lv_obj_t *tabview, const char *name )
{
	lv_obj_t *page = lv_tabview_add_tab( tabview, name );
	lv_obj_set_style_pad_all( page, GUI_GAP, 0 );
	lv_obj_remove_flag( page, LV_OBJ_FLAG_SCROLLABLE );
	return page;
}

void createGui()
{
	lv_display_t *display = lv_display_get_default();
	lv_theme_t *theme = lv_theme_default_init( display, GUI_COLOR_ACCENT, GUI_COLOR_GOOD, true, LV_FONT_DEFAULT );
	lv_display_set_theme( display, theme );

	// Buttons at the bottom change the page
	lv_obj_t *tabview = lv_tabview_create( lv_screen_active() );
	lv_tabview_set_tab_bar_position( tabview, LV_DIR_BOTTOM );
	lv_tabview_set_tab_bar_size( tabview, TAB_BAR_HEIGHT );
	lv_obj_set_style_bg_color( tabview, GUI_COLOR_BACKGROUND, 0 );
	lv_obj_set_style_bg_color( lv_tabview_get_tab_bar( tabview ), GUI_COLOR_CARD, 0 );

	// Sliding the whole page would be slow on this display
	lv_obj_remove_flag( lv_tabview_get_content( tabview ), LV_OBJ_FLAG_SCROLLABLE );

	createDashboard( addPage( tabview, LV_SYMBOL_HOME "  Dashboard" ) );
	createWorldClock( addPage( tabview, LV_SYMBOL_GPS "  World clock" ) );
	createChipPage( addPage( tabview, LV_SYMBOL_SETTINGS "  Chip info" ) );

	updateDashboardTime();
	updateDashboard();
	updateWorldClock();
	updateChipPage();
	lv_timer_create( []( lv_timer_t * )
	{
		updateDashboardTime();
		updateWorldClock();
	}, CLOCK_INTERVAL_MS, NULL );
	lv_timer_create( []( lv_timer_t * ) { updateDashboard(); }, DASHBOARD_INTERVAL_MS, NULL );
	lv_timer_create( []( lv_timer_t * ) { updateChipPage(); }, CHIP_PAGE_INTERVAL_MS, NULL );
}
