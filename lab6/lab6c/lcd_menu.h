#ifndef LCD_MENU_H_
#define LCD_MENU_H_

#include <stdint.h>

#ifndef LCD_PIXEL_WIDTH
#define LCD_PIXEL_WIDTH   (128)
#endif
#ifndef LCD_PIXEL_HEIGHT
#define LCD_PIXEL_HEIGHT  (160)
#endif

void LCD_DrawStringCenteredY(int y_px,
                             const char *text,
                             uint16_t color_fg,
                             uint16_t color_bg,
                             uint8_t size);

int LCD_DrawMenuCentered(const char *items[],
                         int count,
                         uint8_t size,
                         int line_spacing_px,
                         uint16_t color_fg,
                         uint16_t color_bg);

#endif /* LCD_MENU_H_ */
