/***************************************************************************************
 * Project:    Lab 7B – MAX7219 7-Segment Demo with Pause/Resume & Press Counter
 * File:       main.c  (pairs with display.c / display.h, spi.c / spi.h, seg.c / seg.h)
 * Author:     David Cheptegei (with module headers by Jacob Clarey where noted)
 * Date:       2025-10-16
 *
 * Target MCU
 * ----------
 *   STM32F446RE (Nucleo-64)
 *
 * Peripherals & Wiring
 * --------------------
 *   • SPI1 ? MAX7219 driver (common-cathode 7-segment module)
 *       SCK  : PB3 (AF5)
 *       MISO : PB4 (AF5)   [unused by MAX7219]
 *       MOSI : PB5 (AF5)
 *       CS   : PB6 (GPIO output, active-low)
 *   • Push Button (Pause/Resume + Press Counter)
 *       PB0  : Input with internal pull-up, switch to GND (active-low)
 *
 * What This Program Does
 * ----------------------
 *   1) Displays a 0–15 sequence on the MAX7219:
 *        • Single-digit steps (0–9) on digit D4 (address 0x04).
 *        • Two-digit steps (10–15): tens on D3 (0x03), ones on D4 (0x04).
 *   2) Shows the **button press count** on the **last four digits** (right-aligned):
 *        • D1..D4 (addresses 0x01..0x04), LSB at D1/rightmost.
 *   3) All other digits are filled with “0” so only the “currently counting” digit(s)
 *      differ from the background.
 *   4) A single button toggles **Pause/Run** and increments the press counter:
 *        • Debounced (˜15 ms) with **edge detection** (one count per physical press).
 *        • While paused, the display **freezes** at the current step.
 *        • On resume, the sequence **continues from the same step**.
 *   5) Long delays use **delay_with_poll()**:
 *        • Sleeps in 1 ms slices and checks the button, so pause is responsive.
 ***************************************************************************************/
#include <stdint.h>
#include "stm32f4xx.h"
#include "spi.h"
#include "seg.h"
#include "display.h"

//VARIABLE DECLARATION
int pressed = 0;
int counter = 0;

int btn_press(void)
{
    static uint8_t was_down = 0;                      // latch to avoid repeats while held
    uint8_t down = ((GPIOB->IDR & 0x0001) == 0);      // PB0 active-low (pull-up)

    if (down) {
        delayMS(5);                                  // simple debounce
        if ((GPIOB->IDR & 0x0001) == 0) {             // still down?
            if (!was_down) {                          // edge: released -> pressed
                was_down = 1;
                counter++;                            // count one press
            }
        }
    } else {
        was_down = 0;                                 // key released
    }

    /* even counter -> RUN (return 0), odd -> PAUSE (return 1)
       keeps your: if (!pressed) { ... run sequence ... } */
    return (counter % 2) ? 1 : 0;
}
/* ========================================================================== */
/* ===== new helper: keeps button responsive during waits ===== */
int delay_with_poll(uint32_t ms)
{
    while (ms--) {
        int p = btn_press();   // may toggle pause/run
        if (p) {               // now paused: exit early
            pressed = p;
            return 1;          // paused early
        }
        delayMS(1);
    }
    return 0;                  // finished full delay
}



int main(void)
{
    SPI_Init();
		SEG_Init();
		SysTick_Init();
		btn_press();
		SPI_GPIO();
		
uint8_t step = 0;                // <- remembers where you are (0..15)

    while (1) {
        pressed = btn_press();

        if (!pressed) {
					
            show_step(step);         // draw current value
					
					show_press_counter_last4((uint32_t)counter);

            /* wait ~1s BUT allow pausing; if paused early, DO NOT advance step */
            if (delay_with_poll(1000) == 0) {
                // only advance when you actually finished the whole second running
                step = (step + 1) & 0x0F;   // wrap 0..15
            }
        }
        // if paused: do nothing; next loop iteration will still show the same 'step'
        // when unpaused: it resumes from the same 'step' and continues
    }
}


