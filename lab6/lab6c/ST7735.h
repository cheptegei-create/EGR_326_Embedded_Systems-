#ifndef ST7735_H_
#define ST7735_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --------------------------------------------------------------------------
 * Panel geometry (default). Some functions use runtime width/height that
 * update with SetRotation(). You may use these macros for compile-time
 * layout or call ST7735_Width()/ST7735_Height() at run time.
 * -------------------------------------------------------------------------- */
#ifndef ST7735_DEFAULT_WIDTH
#define ST7735_DEFAULT_WIDTH    (128)
#endif
#ifndef ST7735_DEFAULT_HEIGHT
#define ST7735_DEFAULT_HEIGHT   (160)
#endif

/* --------------------------------------------------------------------------
 * Init options (choose the tab color that matches your panel)
 * -------------------------------------------------------------------------- */
#define INITR_GREENTAB   ((uint8_t)0x00)
#define INITR_REDTAB     ((uint8_t)0x01)
#define INITR_BLACKTAB   ((uint8_t)0x02)

/* --------------------------------------------------------------------------
 * Color helpers (RGB565) and a few common colors
 * -------------------------------------------------------------------------- */
#define ST7735_Color565(r,g,b)  ( (uint16_t)( ((r & 0xF8u) << 8) | ((g & 0xFCu) << 3) | ((b) >> 3) ) )

#define ST7735_BLACK   ((uint16_t)0x0000)
#define ST7735_WHITE   ((uint16_t)0xFFFF)
#define ST7735_RED     ((uint16_t)0xF800)
#define ST7735_GREEN   ((uint16_t)0x07E0)
#define ST7735_BLUE    ((uint16_t)0x001F)
#define ST7735_YELLOW  ((uint16_t)0xFFE0)
#define ST7735_CYAN    ((uint16_t)0x07FF)
#define ST7735_MAGENTA ((uint16_t)0xF81F)

/* --------------------------------------------------------------------------
 * Core control
 * -------------------------------------------------------------------------- */
void     ST7735_InitR(uint8_t options);     /* e.g., INITR_REDTAB */
void     ST7735_SetRotation(uint8_t m);     /* 0..3 */
void     ST7735_InvertDisplay(uint8_t i);   /* 0=off, 1=on */

/* Current drawable width/height after rotation */
uint16_t ST7735_Width(void);
uint16_t ST7735_Height(void);

/* --------------------------------------------------------------------------
 * Drawing primitives
 * -------------------------------------------------------------------------- */
void     ST7735_DrawPixel(int16_t x, int16_t y, uint16_t color);
void     ST7735_DrawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);
void     ST7735_DrawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color);
void     ST7735_FillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
void     ST7735_FillScreen(uint16_t color); /* fills full screen */

/* Bitmap: image[] is row-major, top-left first, RGB565 (uint16_t per pixel)
 * x = left, y = bottom baseline (Valvano convention)
 */
void     ST7735_DrawBitmap(int16_t x, int16_t y,
                           const uint16_t *image,
                           int16_t w, int16_t h);

/* --------------------------------------------------------------------------
 * Basic text (fixed 5x7 glyph in 6x8 cell). Foreground on background.
 * -------------------------------------------------------------------------- */
void     ST7735_DrawChar(int16_t x, int16_t y, char c,
                         uint16_t color, uint16_t bg);

/* Scaled text: size=1..N, each cell becomes (6*size) x (8*size) */
void     ST7735_DrawCharS(int16_t x, int16_t y, char c,
                          uint16_t color, uint16_t bg, uint8_t size);

/* Print a NUL-terminated string at pixel position using size scaling */
void     ST7735_DrawString(int16_t x, int16_t y, const char *text,
                           uint16_t color, uint16_t bg, uint8_t size);

/* Optional simple cursor API (character grid, 6x8 cells at size=1) */
void     ST7735_SetCursor(uint16_t col, uint16_t row);
void     ST7735_OutChar(char c);
void     ST7735_OutString(const char *s);

/* --------------------------------------------------------------------------
 * Optional helpers (implemented in .c; no hardware delay)
 * -------------------------------------------------------------------------- */
void     ST7735_ScrollTo(uint16_t y);     /* vertical scroll (0..Height-1) */

/* --------------------------------------------------------------------------
 * Low-level hook (implemented in .c): send a raw RGB565 scanline window.
 * You normally won’t call these directly from user code.
 * -------------------------------------------------------------------------- */
void     ST7735_WriteRect(int16_t x, int16_t y,
                          int16_t w, int16_t h,
                          const uint16_t *data);

#ifdef __cplusplus
}
#endif

#endif /* ST7735_H_ */
