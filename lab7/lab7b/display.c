/*  Author: David Cheptegei
 *  Date: 10/9/23
 *  Description: This is the source file for spi transmission functions.
 *  Notes:
 */
#include "display.h"
#include "spi.h"

const uint8_t segmap[10] = {
    0x7E, /* 0 */
    0x30, /* 1 */
    0x6D, /* 2 */
    0x79, /* 3 */
    0x33, /* 4 */
    0x5B, /* 5 */
    0x5F, /* 6 */
    0x70, /* 7 */
    0x7F, /* 8 */
    0x7B  /* 9 */
};


void show_press_counter_last4(uint32_t val)
{
    /* Leftmost four digits: addr 5..8, least-significant digit on addr=5 */
    for (uint8_t addr = 5; addr <= 8; addr++) {
        uint8_t d = (uint8_t)(val % 10u);
        MAX7219_Write(addr, segmap[d]);
        val /= 10u;
    }
}


/* Write '0' (pattern 0x7E) to all 8 digits so idle digits show zero */
void seg_fill_all_zero(void)
{
    for (uint8_t addr = 1; addr <= 8; addr++) {
        MAX7219_Write(addr, 0x7E);   // pattern for '0' in your table
    }
}

void show_step(uint8_t step)
{
	
		seg_fill_all_zero();
		/* Rightmost four digits: addr 1..4, least-significant digit on addr=1 */
    for (uint8_t addr = 1; addr <= 4; addr++) {
        uint8_t d = (uint8_t)(step % 10u);
        MAX7219_Write(addr, segmap[d]);
        step /= 10u;
    }
	
}
