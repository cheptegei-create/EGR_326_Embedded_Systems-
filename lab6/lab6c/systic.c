#include <stdint.h>
/* Include your device header so CMSIS types are available */
#include "stm32f4xx.h"
#include "systic.h"

#ifndef SysTick_CTRL_ENABLE_Msk
/* Fallback masks if your vendor header is older */
#define SysTick_CTRL_ENABLE_Msk      (1UL << 0)
#define SysTick_CTRL_TICKINT_Msk     (1UL << 1)
#define SysTick_CTRL_CLKSOURCE_Msk   (1UL << 2)
#define SysTick_CTRL_COUNTFLAG_Msk   (1UL << 16)
#endif

void SysTick_Init1msHz(uint32_t core_clock_hz)
{
    uint32_t reload = (core_clock_hz / 1000u) - 1u;  /* 1 ms tick */
    if (reload > 0x00FFFFFFu) { reload = 0x00FFFFFFu; }

    SysTick->CTRL = 0;                 /* disable during setup */
    SysTick->LOAD = reload;            /* 24-bit reload */
    SysTick->VAL  = 0;                 /* any write clears current */
    SysTick->CTRL = SysTick_CTRL_ENABLE_Msk | SysTick_CTRL_CLKSOURCE_Msk; /* enable, core clk */
}

void SysTick_Init(void)
{
    /* default 16 MHz unless you enable PLL */
    SysTick_Init1msHz(16000000u);
}

void SysTick_DelayMs(uint32_t ms)
{
    while (ms--)
    {
        /* COUNTFLAG sets to 1 when timer wraps (every 1 ms now) */
        while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0u) { /* wait */ }
    }
}
