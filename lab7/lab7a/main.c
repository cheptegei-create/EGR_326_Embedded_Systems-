/***************************************************************************************
 * Project:  Lab 7B – MAX7219 7-Segment Sequencer (STM32F446RE, SPI1)
 * Author:   David Cheptegei (with module headers by Jacod Clarey where noted)
 * Date:     2025-10-16
 *
 * Overview
 * --------
 * This firmware drives an 8-digit 7-segment display via a MAX7219 over SPI1.
 * The main demo sequentially animates individual segments across all digits
 * (e.g., segment A left?right, then F/E edges, then D right?left, etc.), with
 * short millisecond delays between updates for visible motion.
 *
 * MCU / Board
 * -----------
 *   • STM32F446RE (Nucleo-64)
 *
 * Peripherals & Pins (SPI1 + GPIO)
 * --------------------------------
 *   • SCK  : PB3 (AF5)
 *   • MISO : PB4 (AF5)  [unused by MAX7219]
 *   • MOSI : PB5 (AF5)
 *   • CS   : PB6 (GPIO output, active-low)
 *   • Systick: 1 ms tick used by delayMS()
 *
 * MAX7219 Initialization (No-Decode, All Digits Enabled)
 * ------------------------------------------------------
 *   • Shutdown      = Normal operation
 *   • Display test  = Off
 *   • Decode mode   = 0x00 (raw segment bitmasks)
 *   • Intensity     = Low (tune as needed)
 *   • Scan limit    = 0..7 (all 8 digits enabled)
 *
 * File Roles
 * ----------
 *   • main.c  – Demo flow: writes raw segment patterns to animate segments
 *               across digits with timed delays.
 *   • seg.c   – Thin MAX7219 driver: initialization + 16-bit (addr,data) writes.
 *   • seg.h   – Public API for MAX7219_Write() and SEG_Init().
 *   • spi.c   – SPI1 + GPIO config, CS control, SysTick and delayMS()
 *               (8-bit MOSI frames; BSRR/ODR for chip-select).
 *   • spi.h   – Pin map (PB3/PB4/PB5/PB6), prototypes for SPI/CS/timing.
 *
 * Build Notes
 * -----------
 *   • Use no-decode mode (raw masks like 0x40 for segment A, 0x7E for '0').
 *   • Ensure IROM1 @ 0x08000000 and correct Flash algorithm for STM32F446RE.
 *   • Initialize SysTick before calling delayMS().
 *
 * License
 * -------
 *   Educational / lab use. Modify as needed; keep this header updated.
 ***************************************************************************************/
#include <stdint.h>
#include "stm32f4xx.h"
#include "spi.h"
#include "seg.h"




int main(void)
{
    SPI_Init();
		SEG_Init();
		SysTick_Init();
		


    while (1) {
			
//Turn all segment A's sequentially

for (uint8_t addr = 0x01; addr <= 0x08; ++addr) {

MAX7219_Write(addr, 0x40);   // address 1 - 8 = Digit0 - 7, data 0x40 = only segment A
	delayMS(50);
MAX7219_Write(addr, 0x00);   // address 1 - 8 = Digit0 - 7, data 0x00 = only segment A
}

MAX7219_Write(0x08, 0x02);   // address 8 = Digit7, data 0x02 = only segment F
delayMS(50);
MAX7219_Write(0x08, 0x00);   // address 8 = Digit7, data 0x00 = only segment F

MAX7219_Write(0x08, 0x04);   // address 8 = Digit7, data 0x04 = only segment E
delayMS(50);
MAX7219_Write(0x08, 0x00);   // address 8 = Digit7, data 0x00 = only segment E

//Turn all segment D's sequentially
for (uint8_t addr = 0x08; addr >= 0x01; --addr) {

MAX7219_Write(addr, 0x08);   // address 8 - 1 = Digit7 - 0, data 0x08 = only segment D
	delayMS(50);
MAX7219_Write(addr, 0x00);   // address 8 - 1 = Digit7 - 0, data 0x00 = only segment D
}

MAX7219_Write(0x01, 0x10);   // address 1 = Digit0, data 0x10 = only segment C
delayMS(50);
MAX7219_Write(0x01, 0x00);   // address 1 = Digit0, data 0x00 = only segment C

MAX7219_Write(0x01, 0x20);   // address 1 = Digit0, data 0x20 = only segment B
delayMS(50);
MAX7219_Write(0x01, 0x00);   // address 1 = Digit0, data 0x00 = only segment B
			
    }
}


