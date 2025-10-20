#include "stm32f4xx.h"
volatile uint32_t msTicks = 0;         // millisecond counter (from SysTick)
volatile uint32_t blink_period = 750; // blink cycle in ms (start = 2s)
volatile uint32_t last_toggle = 0;     // last toggle timestamp
volatile uint32_t last_toggle2 = 0;     // last toggle timestamp
volatile uint8_t led_state = 0;        // 0 = LED1 active, 1 = LED2 active
volatile uint32_t btn_press = 0;       // Button press counter
volatile uint8_t btn_held = 0;   // 1 = button held, 0 = released
volatile uint32_t btn_press1 = 0;       // Button press counter
volatile uint8_t btn_held1 = 0;   // 1 = button held, 0 = released
//volatile uint8_t dir = 0;        // 0 = forward, 1 = reverse

// delay timer
void delayMs1(int n)
{
  int i;
  for (i = n; n > 0; n--)
    for (i = 0; i < 3195; i++)
      ; // just 1 1ms delay here
}

// ---------- SysTick Setup ----------
void SysTick_Init(void)
{
  SysTick->CTRL = 0;          // disable during setup
  SysTick->LOAD = 0x00003E7F; // 16000 - 1 = 0x3E7F (1 ms tick @ 16 MHz)
  SysTick->VAL = 0;
  SysTick->CTRL = 0x00000007; // enable, CPU clk, interrupt
}

// ---------- SysTick Handler ----------
void SysTick_Handler(void)
{
    msTicks++;

    if (blink_period > 0 && (uint32_t)(msTicks - last_toggle) >= blink_period) {
        last_toggle += blink_period;



        if (btn_held) {
            // clear only PA7, PA9, PA11
      GPIOA->ODR &= ~(0x0080 | 0x0200 | 0x0800);

           // if (dir == 0) {
                // ---- Forward: PA10 -> PA12 -> PA14 ----
                if (led_state == 0) {
                    GPIOA->ODR |= 0x0080; // PA7 (RED)
                    led_state = 1;
                }
                else if (led_state == 1) {
                    GPIOA->ODR |= 0x0200; // PA9 (GREEN)
                    led_state = 2;
                }
                else {
                    GPIOA->ODR |= 0x0800; // PA11 (BLUE)
                    led_state = 0;

                }

            } else {
 // clear only PA7, PA9, PA11
      GPIOA->ODR &= ~(0x0080 | 0x0200 | 0x0800);

}

if (btn_held1){ /// if the second button is pressed and held
//last_toggle2 = msTicks;   // reset toggle time
if((blink_period > 0 && (msTicks - last_toggle2) >= blink_period)){
last_toggle2 = msTicks;   // reset toggle time
if(led_state == 0){


GPIOA->ODR |= 0x0800; // PA11 (BLUE)
delayMs1(750);
GPIOA->ODR &= ~0x0800;   // PA10 (blue)

} else if (led_state == 1){
//GPIOA->ODR &= ~0x00001000;   // clear PA12 (red)
GPIOA->ODR |= 0x0080; // PA7 (RED)
delayMs1(750);
GPIOA->ODR &= ~0x0080;   // PA7 (red)

} else if (led_state == 2){
// GPIOA->ODR &= ~0x00004000;   // clear PA14 (green)
GPIOA->ODR |= 0x0200; // PA9 (GREEN)
delayMs1(750);
GPIOA->ODR &= ~0x0200;   // PA9 (green)

}
}else {
// clear only PA7, PA9, PA11
      GPIOA->ODR &= ~(0x0080 | 0x0200 | 0x0800);
}
}

        }        
    }



// the modifed verison for handing the rising edge and falling edge for pc4
void EXTI4_IRQHandler(void)
{
    if (EXTI->PR & 0x00000010) {
        delayMs1(30);  // debounce

        // Read pin state (PC4 is active-low)
        if ((GPIOC->IDR & 0x0010) == 0) {
//btn_press ++;
            btn_held = 1;   // pressed
// dir ^= 1;                 // flip direction on each new press
        } else {
            btn_held = 0;   // released
        }

        EXTI->PR = 0x00000010;  // clear pending
    }
}

// the modifed verison for handing the rising edge and falling edge for pc2
void EXTI2_IRQHandler(void)
{
    if (EXTI->PR & 0x00000004) {
        delayMs1(30);  // debounce

        // Read pin state (PC2 is active-low)
        if ((GPIOC->IDR & 0x0004) == 0) {
//btn_press1 ++;
            btn_held1 = 1;   // pressed pc2
// dir ^= 1;                 // flip direction on each new press
        } else {
            btn_held1 = 0;   // released
        }

        EXTI->PR = 0x00000004;  // clear pending
    }
}



// ---------- MAIN ----------
int main(void)
{
  __disable_irq();

  // Enable GPIOA + GPIOC (bits0,2) and SYSCFG (bit14)
  RCC->AHB1ENR |= 0x00000005;
  RCC->APB2ENR |= 0x00004000;

  // PA7+PA9+PA11 outputs
  GPIOA->MODER &= ~(0x00CCC000); // clear
  GPIOA->MODER |= (0x00444000);  // set output

  // PC4+PC2 inputs with pull-ups
  GPIOC->MODER &= ~(0x00000330); // clear
  GPIOC->PUPDR &= ~(0x00000330); // clear
  GPIOC->PUPDR |= (0x00000110);  // set pull-up

  // EXTI4 -> PC4
  SYSCFG->EXTICR[1] &= ~0x000F;
  SYSCFG->EXTICR[1] |= 0x0002;

// EXTI4 -> PC2
  SYSCFG->EXTICR[0] &= ~0x0F00;
  SYSCFG->EXTICR[0] |= 0x0200;

  // Configure EXTI lines
//  EXTI->IMR |= 0x0014;  // unmask lines 4+2
//  EXTI->FTSR |= 0x0014; // falling edge


// initializing EXTI4 for falling and  rising for pc4
EXTI->IMR  |= 0x00000010;
EXTI->FTSR |= 0x00000010;   // falling (press, active-low)
EXTI->RTSR |= 0x00000010;   // rising (release)


// initialize EXTI2 for falling and rising edges on PC2
EXTI->IMR  |= 0x00000004;   // unmask line 2
EXTI->FTSR |= 0x00000004;   // falling edge (press, active-low)
EXTI->RTSR |= 0x00000004;   // rising edge (release)

  // Enable NVIC IRQs
  NVIC_EnableIRQ(EXTI4_IRQn); // PC4
NVIC_EnableIRQ (EXTI2_IRQn);  // PC2


  SysTick_Init();
  __enable_irq();

  while (1)
{
  }
}