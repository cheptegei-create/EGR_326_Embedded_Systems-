#include "stm32f4xx.h"

volatile uint32_t msTicks = 0;         // millisecond counter (from SysTick)
volatile uint32_t blink_period = 2000; // blink cycle in ms (start = 2s)
volatile uint32_t last_toggle = 0;     // last toggle timestamp
volatile uint8_t led_state = 0;        // 0 = LED1 active, 1 = LED2 active
volatile uint32_t btn_press = 0;       // Button press counter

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

  if (blink_period > 0 && (msTicks - last_toggle) >= (blink_period / 2))
  {
    last_toggle = msTicks;

    if (led_state == 0)
    {
      GPIOA->ODR &= ~0x0400; // clear PA14
      GPIOA->ODR |= 0x0100;  // set   PA12
      led_state = 1;
    }
    else
    {
      GPIOA->ODR &= ~0x0100; // clear PA12
      GPIOA->ODR |= 0x0400;  // set   PA14
      led_state = 0;
    }
  }
}

// ---------- EXTI4 Handler (PB1 on PC4) ----------
void EXTI4_IRQHandler(void)
{
  if (EXTI->PR & 0x0010) // bit4

  {
    delayMs1(30);
    if (EXTI->PR & 0x0010) // bit4
    {
      RCC->CSR |= 0x01000000;
      btn_press++;
      if ((blink_period > 1) && (btn_press > 1))
      {
        blink_period >>= 1; // divide by 2
      }
      EXTI->PR = 0x0010; // clear pending
    }
  }
}

// ---------- EXTI2 Handler (PB2 on PC2) ----------
void EXTI2_IRQHandler(void)
{
  if (EXTI->PR & 0x0004) // bit2

  {
    delayMs1(30);
    if (EXTI->PR & 0x0004) // bit2
    {
      btn_press--;
      if ((blink_period < 2000) && (blink_period > 0) && (btn_press > 0))
      {
        blink_period <<= 1; // multiply by 2
      }
      else
      {
        btn_press = 0;
        GPIOA->ODR &= ~(0x0500); // clear PA8+PA10
      }
      EXTI->PR = 0x0004; // clear pending
    }
  }
}

// ---------- MAIN ----------
int main(void)
{
  __disable_irq();

  // Enable GPIOA + GPIOC (bits0,2) and SYSCFG (bit14)
  RCC->AHB1ENR |= 0x00000005;
  RCC->APB2ENR |= 0x00004000;

  // PA12+PA14 outputs
  GPIOA->MODER &= ~(0x00330000); // clear
  GPIOA->MODER |= (0x00110000);  // set output

  // PC4+PC2 inputs with pull-ups
  GPIOC->MODER &= ~(0x00000330); // clear
  GPIOC->PUPDR &= ~(0x00000330); // clear
  GPIOC->PUPDR |= (0x00000110);  // set pull-up

  // EXTI4 -> PC4
  SYSCFG->EXTICR[1] &= ~0x000F;
  SYSCFG->EXTICR[1] |= 0x0002;

  // EXTI2 -> PC2
  SYSCFG->EXTICR[0] &= ~0x0F00;
  SYSCFG->EXTICR[0] |= 0x0200;

  // Configure EXTI lines
  EXTI->IMR |= 0x0014;  // unmask lines 4+2
  EXTI->FTSR |= 0x0014; // falling edge

  // Enable NVIC IRQs
  NVIC_EnableIRQ(EXTI4_IRQn); // PC4
  NVIC_EnableIRQ(EXTI2_IRQn); // PC2

  SysTick_Init();
  __enable_irq();

  while (1)
  {
    if ((RCC->CSR & 0x0E000000) || (btn_press == 0))
    {
      GPIOA->ODR &= ~(0x0500); // keep LEDs off
      // blink_period = 2000;
      //  btn_press = 0;
      msTicks = 0;
      // while (btn_press == 0){}
    }
  }
}