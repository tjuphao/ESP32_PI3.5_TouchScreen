/*******************************************************/
/* Revision Date       Author   Description            */
/* 0.1      2026-12-13 tjuphao  Initial implementation */
/* 0.2      2026-12-13 tjuphao  Return next line       */
/* 0.3      2026-12-13 tjuphao  Move drawing to LVGL   */
/*******************************************************/

#ifndef CHIP_INFORMATION_H
#define CHIP_INFORMATION_H

#include <stddef.h>

#define CHIP_INFO_LINE_COUNT  11
#define CHIP_INFO_TEXT_SIZE   48

struct ChipInfoLine
{
	const char *name;
	void ( *write )( char *text, size_t size );  // Writes the current value as text
};

// Chip, memory and software information, in the order it is shown
extern const ChipInfoLine chipInfoLines[CHIP_INFO_LINE_COUNT];

// Prints all lines on the serial port.
void printChipInfo();

#endif // CHIP_INFORMATION_H
