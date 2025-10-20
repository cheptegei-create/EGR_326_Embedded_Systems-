/*******************************************************************************

********************************************************************************/

//All libraries that are needed for this lab
#include "stm32f4xx.h"
#include "stdio.h"
#include "stdlib.h"
#include "math.h"
#include "led_library.h"

int main(void) {

    GPIO_SetUp();              // setting up pa 4, 6, and 8 as outputs and PA10 as input for the pb ... pupdr
    sysTickinit();             // initialise SysTick timer

    int check = 0;             // keeping track of when the LED is on , 0=r, 1=g, 2=b and it will start with 0
    GPIOA->BSRR = 0xFFFF0000;  // making sure all LEDs are OFF at reset

    while (1) {

        /* ---- PA10 press/hold -> show current color while held ---- */
        while ( (GPIOA->IDR & 0x0400) == 0 ) {   // PA10 active LOW

            // debounce
            sysTickdelay(10);                 // 20 ms delay
            if ( (GPIOA->IDR & 0x0400) != 0 ) break;  // if PA10 is high stop

            // turn OFF all LEDs first
            GPIOA->ODR &= ~(0x0010 | 0x0040 | 0x0100); // PA4, PA6, PA8 off

            // turn on colors to cycle through
            if (check == 0) {
                GPIOA->ODR |= 0x0010;   // toggle PA4 when check is 0
            } else if (check == 1) {
                GPIOA->ODR |= 0x0040;   // toggle PA6 when check is 1
            } else if (check == 2){
                GPIOA->ODR |= 0x0100;   // toggle PA8 when check is 2
            }

            // keep LED ON while button is held
            while ( (GPIOA->IDR & 0x0400) == 0 ) { /* hold */ }
            // ensure truly released
            check = (check + 1) % 3;                   // next press -> next color
       
        }

        // button released: turn LED OFF and advance to next color
        GPIOA->ODR &= ~(0x0010 | 0x0040 | 0x0100);     // all OFF
       

     
    }
}