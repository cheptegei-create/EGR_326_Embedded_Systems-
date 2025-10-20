// ST7735.c  (replace the contents of the wrappers)

#include <stdint.h>
#include "ILI9341.h"

// ---------------- ST7735 compatibility layer ----------------

#define INITR_GREENTAB   ((uint8_t)0x00)
#define INITR_REDTAB     ((uint8_t)0x01)
#define INITR_BLACKTAB   ((uint8_t)0x02)

void ST7735_InitR(uint8_t options) {
  (void)options;
  Display_Init();              // ILI9341 init
  // Rotate_Display(1);        // optional: pick orientation if you want
}

void ST7735_FillScreen(uint16_t color) {
  Fill_Screen(color);
}

/* Valvano ST7735 y is a baseline at the bottom; convert to top-left y0 */
void ST7735_DrawBitmap(int16_t x, int16_t y, const uint16_t *image, int16_t w, int16_t h) {
  int16_t y0 = (int16_t)(y - h + 1);
  // ILI9341 Draw_Bitmap uses top-left origin
  // Build a small tImage16bit wrapper to re-use your function:
  tImage16bit tmp = { .data = image, .width = (uint16_t)w, .height = (uint16_t)h, .dataSize = (uint32_t)w*(uint32_t)h };
  Draw_Bitmap((uint16_t)x, (uint16_t)y0, &tmp);
}

void ST7735_DrawCharS(int16_t x, int16_t y, char c, uint16_t color, uint16_t bg, uint8_t size) {
  (void)bg; // DrawCharS in your driver draws fg/bg boxes for size>1 as needed
  DrawCharS(x, y, c, (int16_t)color, (int16_t)bg, size);
}
