/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/*******************************************************/

#ifndef GUI_CHIP_PAGE_H
#define GUI_CHIP_PAGE_H

#include <lvgl.h>

// Page 2: chip, memory and software information, and the touch test button.
void createChipPage( lv_obj_t *page );

// Shows the newest values.
void updateChipPage();

#endif // GUI_CHIP_PAGE_H
