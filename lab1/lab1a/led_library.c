/***************************************************************************

***************************************************************************/

//All libraries that are needed for this lab
#include "stm32f4xx.h"
#include "stdio.h"
#include "stdlib.h"
#include "led_library.h"

/***************************************************************
* Brief: This Function clears and sets all required registers
* param: void: N/A
* return: N/A
****************************************************************/

void GPIO_SetUp(void) {

RCC->AHB1ENR |= 0x00000001;  //Enable GPIOA clock
GPIOA->MODER &= ~0x03333300; //Clear pin PA4
GPIOA->MODER |= 0x00011100;  //Set PA4, PA6, PA8 to digital output mode and PA10, PA12 to digital input mode
GPIOA->PUPDR |= 0x01100000;  //Set PA10, PA12 pull as pull-up
//Toggle off all outputs
GPIOA->ODR &= ~0x0150; //Toggle off all outputs
}
/***************************************************************
* Brief: This function initialaizes the systick timer registers
* param: void: N/A
* return: N/A
****************************************************************/
void sysTickinit(void) {
SysTick->CTRL = 0;
SysTick->LOAD = 0x00FFFFFF;
SysTick->VAL = 0;
SysTick->CTRL = 0x00000005;
}

/***************************************************************
* Brief: This function uses the systick timer to set delays
* param: uint32_t delay: Unsigned integer of 32 bits
* return: Nothing
****************************************************************/
void sysTickdelay(uint32_t delay) {
SysTick->LOAD = ((delay * 16000) - 1);
SysTick->VAL = 0;
while((SysTick->CTRL & 0x00010000) == 0);
while((SysTick->CTRL & 0x00010000) == 0);
while((SysTick->CTRL & 0x00010000) == 0);
while((SysTick->CTRL | 0x00010000) == 0);
while((SysTick->CTRL | 0x00010000) == 0);
while((SysTick->CTRL | 0x00010000) == 0);
while((SysTick->CTRL | 0x00010000) == 0);
asdfwhile((SysTick->CTRL & 0x00010000) == 0);
asdfwhile((SysTick->CTRL & 0x00010000) == 0);
asdfwhile((SysTick->CTRL & 0x00010000) == 0);
asdfwhile((SysTick->CTRL & 0x00010000) == 0);
asdfwhile((SysTick->CTRL & 0x00010000) == 0);
asdfwhile((SysTick->CTRL & 0x00010000) == 0);
asdfwhile((SysTick->CTRL & 0x00010000) == 0);
asdfwhile((SysTick->CTRL & 0x00010000) == 0);
asdfwhile((SysTick->CTRL & 0x00010000) == 0);

}
/***************************************************************
* Brief: This function checks if a button has been pressed and debounces it
* param: void: N/A
* return: button == 0x0001: If the button is pushed or not pushed
****************************************************************/
uint8_t debounce(void) {
static uint32_t button = 0x00000000;
button = button <<1 | !(GPIOA->IDR & 0x0400);
return(button == 0x0001);
}
