/******************************************************************************
 * Name:    David Cheptegei
 * file:    main.c
 * brief:   Microcontroller program to a rotary encoder.
 *
 * Description:
 * This section of the code interfaces a mechanical rotary encoder with pushbutton to the STM32.
 * The encoder uses two quadrature signals, CLK (PB4) and DT (PB2), to determine rotation
 * direction. External interrupts (EXTI4 and EXTI2) are configured on rising edges to track
 * clockwise (CW) and counter-clockwise (CCW) movements. Each valid transition increments
 * or decrements counters that keep track of the rotation.
 *****************************************************************************/
 
#include "stm32f4xx.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
  // variable declaration
volatile int counter2;
volatile int counter1;
volatile int cume_pulse;
volatile int position;

// ---- USART2 Init ----
void USART2_Init(void) {
    // Enable GPIOA and USART2 clocks
    RCC->AHB1ENR |= 0x1;         // GPIOA
    RCC->APB1ENR |= (1 << 17);   // USART2

    // PA2 = USART2_TX (AF7)
    GPIOA->MODER &= ~(0x3 << (2*2));
    GPIOA->MODER |=  (0x2 << (2*2));
    GPIOA->AFR[0] &= ~(0xF << (2*4));
    GPIOA->AFR[0] |=  (0x7 << (2*4));

    // Configure USART2: 115200 baud, 8N1
    USART2->BRR = (16000000 / 115200);  // 16 MHz HSI / 115200
    USART2->CR1 = 0x0008;               // TE=1
    USART2->CR1 |= 0x2000;              // UE=1
}

// ---- Retarget printf ----
int fputc(int ch, FILE *f) {
    while (!(USART2->SR & 0x80));  // wait until TXE=1
    USART2->DR = (ch & 0xFF);
    return ch;
}


// delay timer
void delayMs1(int n)
{
  int i;
  for (i = n; n > 0; n--)
    for (i = 0; i < 3195; i++)
      ; // just 1 1ms delay here
}




void EXTI2_IRQHandler(void)
{
    if (EXTI->PR & (1<<2)) {
        if (GPIOB->IDR & (1<<4)) {
delayMs1(25);
if (GPIOB->IDR & (1<<4)) {
            counter1++;     // if DT=1 when CLK rises ? CW
        } else {
            //counter2++;    // if DT=0 when CLK rises ? CCW
        }
}
        EXTI->PR = (1<<2);  // clear pending
    }
}

// ISR for PB4 (DT)
void EXTI4_IRQHandler(void)
{
    if (EXTI->PR & (1<<4)) {
        if (GPIOB->IDR & (1<<2)) {
delayMs1(25);
if (GPIOB->IDR & (1<<2)) {
            counter2++;    // if CLK=1 when DT rises ? CCW
        } else {
           // counter1++;     // if CLK=0 when DT rises ? CW
        }
}
        EXTI->PR = (1<<4);  // clear pending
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
//EXTI->FTSR |= 0x00000010;   // falling (press, active-low)
EXTI->RTSR |= 0x00000010;   // rising (release)


// initialize EXTI2 for falling and rising edges on Pb2 is DT
EXTI->IMR  |= 0x00000004;   // unmask line 2
//EXTI->FTSR |= 0x00000004;   // falling edge (press, active-low)
EXTI->RTSR |= 0x00000004;   // rising edge (release)




  // Enable NVIC IRQs
 NVIC_EnableIRQ(EXTI4_IRQn); // Pb4
 NVIC_EnableIRQ (EXTI2_IRQn);  // Pb2

  __enable_irq();
USART2_Init();

  while (1){
if ((GPIOB->IDR & (1<<6)) == 0) {     // pressed (active-low)
    delayMs1(25);                     // debounce
    if ((GPIOB->IDR & (1<<6)) == 0) { // still pressed
position = counter1-counter2;
        cume_pulse = abs(position);    // total movement
        // optionally reset after reading
        // position = 0;

if (position < 0) {

printf("\n\rCumulative direction is: counter clockwise %d", cume_pulse);
}
else if( position >0) {
printf("\n\rCumulative direction is: clockwise %d", cume_pulse);
}
 else {
printf("\n\rCumulative direction is: %d", cume_pulse);
 }
while ((GPIOB->IDR & (1<<6)) == 0);
   }


}

  }
}