

/***************************************************************************

***************************************************************************/

#ifndef led_library_h
#define led_library_h
#include "stm32f4xx.h"
#include "stdio.h"
#include "stdlib.h"

void GPIO_SetUp(void);             // Prototype funtion for GPIO setup
void sysTickinit(void);            // Prototype function for systick initialiation
uint8_t debounce(void);            // Prototype funtion for debouncing
void sysTickdelay(uint32_t delay); // Prototype function for systick delay

#endif