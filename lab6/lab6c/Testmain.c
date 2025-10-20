/***************************************************************************************
 * Part III – Update characters at different places on the LCD
 * Flow: TL -> TR -> BR -> BL -> Center, each shows 0..9 with size-6 font.
 * Delay: 300 ms between numbers, 2 s at end, then repeat forever.
 ***************************************************************************************/
#include <stdint.h>
#include "stm32f4xx.h"
#include "ILI9341.h"
#include "ST7735.h"     /* ST7735_* API (shim maps to your ILI9341 driver) */

/* If your panel is 240x320 (ILI9341), keep these defaults. For 128x160, change to 128/160. */
#ifndef LCD_PIXEL_WIDTH
#define LCD_PIXEL_WIDTH   240
#endif
#ifndef LCD_PIXEL_HEIGHT
#define LCD_PIXEL_HEIGHT  320
#endif

#define FG  0xFFFFu  /* white */
#define BG  0x0000u  /* black */

/* 5x7 font in 6x8 cell; ST7735_DrawCharS scales by 'size' */
static void draw_count_at(int x, int y, uint8_t size)
{
    const int cw = 6 * (int)size;
    const int ch = 8 * (int)size;
    (void)cw; (void)ch; /* not strictly needed, but kept for clarity */

    for (char d = '0'; d <= '9'; ++d) {
        ST7735_DrawCharS((int16_t)x, (int16_t)y, d, FG, BG, size);
        delayMS(300);
    }
}

int main(void)
{
    const uint8_t SIZE = 6;
    const int cw = 6 * (int)SIZE;
    const int ch = 8 * (int)SIZE;

    SysTick_Init();                    /* 1 ms tick using SystemCoreClock */
    ST7735_InitR(INITR_REDTAB);          /* mapped to your ILI9341 init */
    ST7735_FillScreen(BG);               /* start with black background */

    /* Corner coordinates (top-left origin for DrawCharS) */
    const int x_tl = 2,                   y_tl = 2;
    const int x_tr = LCD_PIXEL_WIDTH  - cw - 2,  y_tr = 2;
    const int x_br = LCD_PIXEL_WIDTH  - cw - 2,  y_br = LCD_PIXEL_HEIGHT - ch - 2;
    const int x_bl = 2,                   y_bl = LCD_PIXEL_HEIGHT - ch - 2;

    /* Center coordinate */
    const int x_c  = (LCD_PIXEL_WIDTH  - cw) / 2;
    const int y_c  = (LCD_PIXEL_HEIGHT - ch) / 2;

    while (1) {
        /* Top-left */
        draw_count_at(x_tl, y_tl, SIZE);

        /* Top-right */
        draw_count_at(x_tr, y_tr, SIZE);

        /* Bottom-right */
        draw_count_at(x_br, y_br, SIZE);

        /* Bottom-left */
        draw_count_at(x_bl, y_bl, SIZE);

        /* Center */
        draw_count_at(x_c,  y_c,  SIZE);

        delayMS(2000);           /* pause 2 s and repeat */
        ST7735_FillScreen(BG);           /* optional clear between loops */
    }
}
