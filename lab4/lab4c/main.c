/******************************************************************************
 * Name:    David Cheptegei
 * file:    main.c
 * brief:   Microcontroller program to control LEDs using a rotary encoder
 *          and a keypad input.
 *
 * Description:
 * This program interfaces a rotary encoder (PB2 and PB4) and a 12-key keypad
 * to control two LEDs (PB12 - Blue, PB14 - Red) on an STM32 microcontroller.
 *****************************************************************************/

#include "keypad.h"

  // variable declaration
volatile int counter;
volatile int key;
volatile int position;
volatile int turns;


// delay timer
void delayMs1(int n)
{
  int i;
  for (i = n; n > 0; n--)
    for (i = 0; i < 3195; i++)
      ; // just 1 1ms delay here
}



// ISR for PB4 (DT)
void EXTI4_IRQHandler(void)
{
    if (EXTI->PR & (1<<4)) {
		delayMs1(1);
				uint8_t clk = (GPIOB->IDR & (1<<4)) >> 4; //0
        uint8_t dt  = (GPIOB->IDR & (1<<2)) >> 2; //0

        if (dt != clk) {
            counter++; // clockwise only
        }
				
        EXTI->PR = (1<<4);  // clear pending
			}
}

// LED logic
void lights(volatile int angl, volatile int rev) {

if ((rev > 0) && (rev == angl)){
GPIOB->ODR = (GPIOB->ODR & ~0x5000) | 0x1000;  // PB12 on, PB14 off
}
else if(rev > angl) {
GPIOB->ODR = (GPIOB->ODR & ~0x5000) | 0x4000;  // PB14 on, PB12 off
} else {
  GPIOB->ODR &= ~0x5000;  // both off
}

}


// ---------- MAIN ----------
int main(void)
{
  __disable_irq();

// Enable GPIOC (bits0,2)
RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;   // enable SYSCFG clock

//  RCC->APB2ENR |= 0x00004000;

// PB6 for the sw(switch on the selector
GPIOB->MODER &= ~(0x00003000); // clear
GPIOB->PUPDR &= ~(0x00003000); // clear
GPIOB->PUPDR |= (0x00001000);  // set as pull up 01
	
	// pb12 is blue LED and pb14 is red LED
GPIOB->MODER &= ~(0x33000000); // clear
GPIOB->MODER |= (0x11000000); // set
GPIOB->ODR &= ~(0x5000);  // set pb12 & 14 low


// PB2+PB4 inputs
GPIOB->MODER &= ~(0x00000330); // clear
GPIOB->PUPDR &= ~(0x00000330); // clear
//GPIOB->PUPDR |= (0x00500000);  // set pull-up not necessary bc it not a btn
 
// EXTI4 -> Pb4
  SYSCFG->EXTICR[1] &= ~0x000F;
  SYSCFG->EXTICR[1] |= 0x0001;

// EXTI4 -> Pb2
  SYSCFG->EXTICR[0] &= ~0x0F00;
  SYSCFG->EXTICR[0] |= 0x0100; // hex val for pb



// initializing EXTI4 for falling and  rising for pb4 is clk
EXTI->IMR  |= 0x00000010;
EXTI->RTSR |= 0x00000010;   // rising (release)

EXTI->IMR &= ~(1 << 2); // mask PB2 interrupt





  // Enable NVIC IRQs
 NVIC_EnableIRQ(EXTI4_IRQn); // Pb4


  __enable_irq();

USART2_Init();
Systick_Init();
keypad_init();


while (1){
        
key = Read_Keypad();   // 0 if none, 1..12 if pressed
turns = counter % 21; // ensuring our turn range is between 0 and 20

if ((GPIOB->IDR & (1<<6)) == 0) {     // sw pressed (active-low)
    delayMs1(25);                     // debounce
    if ((GPIOB->IDR & (1<<6)) == 0) { // still pressed
			counter =0;
			GPIOB->ODR &= ~0x5000; //Turn LED off
		}
		
	}

if (key != 0) {  // a key is pressed
    switch(key) {
        case 1: position = 5;  break;
        case 2: position = 10; break;
        case 3: position = 15; break;
        case 4: position = 20; break;
    }
    printf("Key %d pressed, target position: %d\n\r", key, position);
}
lights(position, turns);

// Do NOT overwrite position if key == 0
Systick_Delay(50);
}

}
