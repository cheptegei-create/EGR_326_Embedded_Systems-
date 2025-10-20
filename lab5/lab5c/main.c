/***************************************************************************************
 * File:        EGR326_Lab5.c
 * Course:      EGR 326 – Microcontrollers
 * Lab:         Lab 5 – I2C RTC and Keypad Interface
 * Author(s):   [David Cheptegei], [Lab Partners: Jason Graymore]
 * Date:        [10/03/2025]
 * Professor:   [Professor Krug]
 *
 * Description:
 *   This program demonstrates interfacing the STM32F4 microcontroller with a 
 *   DS3231 Real-Time Clock (RTC) module and a 4x3 keypad over I2C and GPIO. 
 *   Time/date values are displayed over USART2 using Tera Term, and the keypad 
 *   is used both to view current RTC data and to set new time/date values. 
 *   Additionally, the DS3231's internal temperature sensor is read and displayed.
 ****************************************************************************************/
#include "keypad.h"


int main(void) {
    
    I2C_Init();
    USART2_Init();
	  Systick_Init();
    keypad_init();

    printf("******************Welcome to your RTC Database***************************\n\r");
	printf("Press * temperature and # for date and time\n\r");
	printf("Press # and then 0 to display the stored date (day, month, year). \n\r");
	printf("Press # and then 1 to display the stored time (hours, minutes, seconds). \n\r");
	printf("Press * and then 2 to display the current tempeture degC\n\r");

    while (1) {

		print_data();
		Systick_Delay(1000);    // print every second

    }
	
}