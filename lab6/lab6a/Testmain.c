/*
 * Author: Jacob Clarey
 * Date: 9/21/2024
 * Description: This main file incorporates a ClockConfig setup for the STM32F446RE IC with a SPI ILI9341 Driver code.
 * It shows off a the font and image functions as well as a rectangle screensaver loop.
 * Notes: The included headers and
 * sources are used to drive the LCD, provide images/fonts, and modify the system clock frequency.
 *
 * The wiring used for the ILI9341 module was as follows in the format MCU Pin->Display Pin, GPIOXX->SCK, GPIOXX->MOSI,
 * GPIOXX->CS, GPIOXX->RST, GPIOXX->DCX, 5V->VCC, GND->GND, 3.3V->LED
 *
 * In the ILI9341.h header file, CS, RST, and DCX are modifiable through simply changing the #define values.
 */

#include "ILI9341.h"
#include "RccConfig.h"
#include "font_ubuntu_mono_24.h"
#include "font_freemono_mono_bold_24.h"
#include "my_photos.h"
#include "spi.h"
#include <stdlib.h>
#include <stm32f446xx.h>


// --- helpers to measure text width from your tFont/tChar tables ---
static const tImage* find_glyph(const tFont* font, char c) {
    // linear search through font->chars (your fonts are small enough for this)
    for (int i = 0; i < font->length; ++i) {
        if ((char)font->chars[i].code == c) {
            return font->chars[i].image;
        }
    }
    // fallback to space if not found
    for (int i = 0; i < font->length; ++i) {
        if ((char)font->chars[i].code == ' ') {
            return font->chars[i].image;
        }
    }
    return NULL;
}

static uint16_t text_width_px(const char* s, const tFont* font) {
    uint16_t w = 0;
    for (const char* p = s; *p; ++p) {
        const tImage* g = find_glyph(font, *p);
        if (g) w += g->width;
    }
    return w;
}

// center-on-screen helper
static inline uint16_t centered_x(const char* s, const tFont* font) {
    uint16_t w = text_width_px(s, font);
    return (TFT_WIDTH > w) ? (uint16_t)((TFT_WIDTH - w) / 2) : 0;
}

// Part I  
static uint16_t font_height_px(const tFont* font) {
    #ifdef FONT_HAS_HEIGHT
    return font->height;
    #else
    return 24; // fallback for your bundled fonts
    #endif
}

static void part1_demo(void) {
    extern const tFont font_ubuntu_mono_24;

    // 1) Clear to black
    Fill_Screen(BLACK);

    // 2) Title
    const char* title = "EGR 326";
    uint16_t x_title = centered_x(title, &font_ubuntu_mono_24);
    uint16_t y_title = (TFT_HEIGHT / 2) - 36;  // a bit above center
    Draw_String_NoBG(x_title, y_title, (char*)title, RED, &font_ubuntu_mono_24);

    // 3) Three names on three different lines
    const char* names[] = {
        "David Cheptegei",
        "Josh Graymoore"
    };
    const uint16_t colors[] = { GREEN, BLUE, YELLOW }; // pick any colors you like

    uint16_t line = y_title + 10 + font_height_px(&font_ubuntu_mono_24); // start below title
    uint16_t step = font_height_px(&font_ubuntu_mono_24) + 6;            // line spacing

    for (int i = 0; i < 3; ++i) {
        uint16_t x = centered_x(names[i], &font_ubuntu_mono_24);
        Draw_String_NoBG(x, line, (char*)names[i], colors[i], &font_ubuntu_mono_24);
        line += step;
    }
}

int main(void) {
    // SysClockConfig();   // optional if you want faster SPI
    Display_Init();

    //To rotate to display landscape
    //Rotate_Display(1);

    part1_demo();   // 
    while (1) { }
}
/* EOF */


