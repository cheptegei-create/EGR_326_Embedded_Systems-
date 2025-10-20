/***************************************************************************************
 * Demo: Splash (3 s) -> clear -> centered 2× menu (4 lines) on ST7735 (128x160)
 * Board: TM4C123 / LM4F120 (Keil MDK)
 * Drivers: Valvano ST7735.c/.h
 ***************************************************************************************/
#include <stdint.h>
#include "ST7735.h"
#include "ILI9341.h"
#include "lcd_menu.h"
#include "dr_krug.h"    /* Generated RGB565 array */
#include "prof_face_rgb565.h"

int main(void)
{
    const char *menu_items[4] = {
        "1) Start Demo",
        "2) Fonts",
        "3) Image",
        "4) Exit"
    };

    /* 1 ms timebase (16 MHz). If you later enable PLL to 80 MHz, call SysTick_Init1msHz(80000000). */
    SysTick_Init();

    /* Init LCD (pick REDTAB or BLACKTAB to match your panel) */
    ST7735_InitR(INITR_REDTAB);
    ST7735_FillScreen(0xFFFF);         /* white */

    /* Splash: center a 120x120 bitmap: x=4, y=159 baseline on 128x160 */
    //ST7735_DrawBitmap(4, 159, dr_krug, 120, 120);
		ST7735_DrawBitmap(0, 320, dr_krug, 240, 320);
    delayMS(3000);

    /* Clear */
    ST7735_FillScreen(0x0000);         /* black */

    /* Centered 2× menu with 6 px extra spacing */
    (void)LCD_DrawMenuCentered(menu_items, 4, 2, 6, 60, 0);

    while (1) {
        /* TODO: add buttons to navigate the menu */
    }
}
