#include <stdint.h>
#include "ST7735.h"      /* Valvano driver */
#include "lcd_menu.h"

/* Valvano default font cell = 6x8 (5x7 glyph) */
#define LCD_FONT_CELL_W   (6)
#define LCD_FONT_CELL_H   (8)

static int LCD_StringLength(const char *s)
{
    int n = 0;
    if (s != 0) { while (s[n] != '\0') { n++; } }
    return n;
}

void LCD_DrawStringCenteredY(int y_px,
                             const char *text,
                             uint16_t color_fg,
                             uint16_t color_bg,
                             uint8_t size)
{
    int len, width_px, x_px, i;

    if ((text == 0) || (size == 0u)) { return; }

    len      = LCD_StringLength(text);
    width_px = len * (LCD_FONT_CELL_W * (int)size);
    x_px     = (LCD_PIXEL_WIDTH - width_px) / 2;
    if (x_px < 0) { x_px = 0; }

    for (i = 0; i < len; i++) {
        int x_char = x_px + (i * LCD_FONT_CELL_W * (int)size);
        ST7735_DrawCharS((int16_t)x_char,
                         (int16_t)y_px,
                         text[i],
                         color_fg,
                         color_bg,
                         size);
    }
}

int LCD_DrawMenuCentered(const char *items[],
                         int count,
                         uint8_t size,
                         int line_spacing_px,
                         uint16_t color_fg,
                         uint16_t color_bg)
{
    int line_h, total_h, y0, i;

    if ((items == 0) || (count <= 0) || (size == 0u)) { return 0; }
    if (line_spacing_px < 0) { line_spacing_px = 0; }

    line_h  = (LCD_FONT_CELL_H * (int)size) + line_spacing_px;
    total_h = count * line_h;
    y0      = (LCD_PIXEL_HEIGHT - total_h) / 2;
    if (y0 < 0) { y0 = 0; }

    for (i = 0; i < count; i++) {
        int y_line = y0 + (i * line_h);
        LCD_DrawStringCenteredY(y_line, items[i], color_fg, color_bg, size);
    }
    return y0;
}
