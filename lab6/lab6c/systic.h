#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

/* Initialize SysTick to generate a 1 ms time base.
 * Pass your core clock in Hz (e.g., 16000000 for 16 MHz, 80000000 for 80 MHz).
 */
void SysTick_Init1msHz(uint32_t core_clk_hz);

/* Convenience: assume 16 MHz default (no PLL). */
void SysTick_Init(void);

/* Busy-wait delay in milliseconds using the COUNT flag. */
void SysTick_DelayMs(uint32_t ms);

#endif /* SYSTICK_H */
