/*******************************************************************************

********************************************************************************/

// All libraries that are needed for this lab
#include "stm32f4xx.h"
#include "stdio.h"
#include "stdlib.h"
#include "math.h"
#include "led_library.h"

// variable declaration
int check = 0; // keeping track of when the LED is on , 0=r, 1=b, 2=g and it will start with 0
int reset_flag = 0;
int flag = 0;

int main(void)
{

    GPIO_SetUp();  // setting up pa 4, 6, and 8 as outputs and PA10 as input for the pb ... pupdr
    sysTickinit(); // initialize SysTick timer

    while (1)
    {
        //int pb1 = 0;
        //int pb2 = 0;
        int both = 0;
        //Turn off all LEDs when both buttons are pressed
        if ((GPIOA->IDR & 0x1400) == 0)
        {
        //debounce
        //while ((GPIOA->IDR & 0x1400) == 0)
         sysTickdelay(10); // 10 ms delay
        // if ((GPIOA->IDR & 0x1400) != 0)
        //    break; // if PA12 & PA10 is high stop
        //RCC->CSR |= 0x0E000000;
        both = 1;
        GPIOA->ODR &= ~(0x0150); // turn off all LEDs
        while ((GPIOA->IDR & 0x1400) == 0)
        { /*Hold*/
        }
        }

        /* ---- PA10 press/hold -> show current color while held ---- */
        while ((GPIOA->IDR & 0x0400) == 0)
        { // PA10 active LOW

            // debounce
            sysTickdelay(10); // 10 ms delay
				//	pb1 = 1;
            if ((GPIOA->IDR & 0x0400) != 0)
                break; // if PA10 is high stop
            
            if (both)
            {
                GPIOA->ODR &= ~(0x0150); // turn off all LEDs
                break;                   // if PA12 & PA10 is high stop
            }

            // turn OFF all LEDs first
            // GPIOA->ODR &= ~(0x0150); //turn off all LEDs
            RCC->CSR |= 0x01000000;
            reset_flag = 0;

            // turn on colors to cycle through
            if (check == 0)
            {
                GPIOA->ODR |= 0x0010; // toggle PA4 when check is 0 (Red)
            }
            else if (check == 1)
            {
                GPIOA->ODR |= 0x0040; // toggle PA6 when check is  (Blue)
            }
            else if (check == 2)
            {
                GPIOA->ODR |= 0x0100; // toggle PA8 when check is 2 (Green)
            }

            // keep LED ON while button is held
            while ((GPIOA->IDR & 0x0400) == 0)
            { /* hold */
            }
            // ensure truly released
            check = (check + 1) % 3; // next press -> next color
            // button released: turn LED OFF and advance to next color

            if (flag == 1)
            {
                GPIOA->ODR &= ~(0x0140); // turn off all LEDs
            }
            else if (flag == 2)
            {
                GPIOA->ODR &= ~(0x0110); // turn off all LEDs
            }
            else if (flag == 3)
            {
                GPIOA->ODR &= ~(0x0050); // turn off all LEDs
            }
            else
            {
                GPIOA->ODR &= ~(0x0150); // turn off all LEDs
            }
        }

        // Turn off all LEDs upon reset
        if (RCC->CSR & 0x0E000000)
        {
            GPIOA->ODR &= ~(0x0150); // turn off all LEDs
            reset_flag = 1;
        }

        while ((GPIOA->IDR & 0x1000) == 0)
        { // PA12 active

            // debounce
            sysTickdelay(10); // 10 ms delay
					//pb2 = 1;
            if ((GPIOA->IDR & 0x1000) != 0)
                break; // if PA12 is high stop
            
            if (both)
            {
                GPIOA->ODR &= ~(0x0150); // turn off all LEDs
                break;                   // if PA12 & PA10 is high stop
            }

            if (reset_flag)
            {
                GPIOA->ODR |= 0x0040; // turn on blue LED
                // GPIOA->ODR &= ~(0x0150); //turn off all LEDs
            }
            else if (!reset_flag)
            {
                // turn on colors to cycle through
                if (check == 0)
                {
                    GPIOA->ODR |= 0x0010; // toggle PA4 when check is 0 (RED)
                    flag = 1;
                }
                else if (check == 1)
                {
                    GPIOA->ODR |= 0x0040; // toggle PA6 when check is  (GREEN)
                    flag = 2;
                }
                else if (check == 2)
                {
                    GPIOA->ODR |= 0x0100; // toggle PA8 when check is 2 (BLUE)
                    flag = 3;
                }
            }

            while ((GPIOA->IDR & 0x1000) == 0)
            { /*Hold*/
            }
        }
    }
}