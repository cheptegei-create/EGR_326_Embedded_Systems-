/***************************************************************************************
 * File:        EGR326_Lab5.c
 * Course:      EGR 326 – Microcontrollers
 * Lab:         Lab 5 – I2C RTC and Keypad Interface
 * Author(s):   [David Cheptegei], [Lab Partners: Jason Graymore]
 * Date:        [10/3/2025]
 * Professor:   [Professor Krug]
 * Description:
 *   - Initializes the SysTick timer, keypad, I2C, and USART2 for serial communication.
 *   - Continuously scans the keypad for user input.
 *   - Pressing the * key displays the current time and date read from the RTC.
 *   - Time and date values are read in BCD format from DS3231 registers, converted
 *     to decimal, and sent to Tera Term for display.
 ***************************************************************************************/
#include "keypad.h"


int main(void) {
    
    I2C_Init();
    USART2_Init();
	  Systick_Init();
    keypad_init();

    
printf("Welcome to your RTC Database\n\r");
printf("Press * to view the current time and # to set the date and time\n\r");
    while (1) {
			//printf("teraterm");

		print_data();
		Systick_Delay(1000);    // print every second

    }
	
}