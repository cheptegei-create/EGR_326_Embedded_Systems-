#include "stm32f4xx.h"
volatile uint32_t msTicks = 0;         // millisecond counter (from SysTick)
volatile uint32_t blink_period = 2000; // blink cycle in ms (start = 2s)
volatile uint32_t last_toggle = 0;     // last toggle timestamp
volatile uint8_t led_state = 0;        // 0 = LED1 active, 1 = LED2 active
volatile uint32_t btn_press = 0;       // Button press counter
volatile uint8_t btn_held = 0;         // 1 = button held, 0 = released
volatile uint8_t dir = 0;              // 0 = forward, 1 = reverse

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

  if (blink_period > 0 && (uint32_t)(msTicks - last_toggle) >= blink_period)
  {
    last_toggle += blink_period;

    if (btn_held)
    {
      // clear only PA7, PA9, PA11
      GPIOA->ODR &= ~(0x0080 | 0x0200 | 0x0800);

      if (dir == 0)
      {
        // ---- Forward: PA7 -> PA9 -> PA11 ----
        if (led_state == 0)
        {
          GPIOA->ODR |= 0x0080; // PA7 (RED)
          led_state = 1;
        }
        else if (led_state == 1)
        {
          GPIOA->ODR |= 0x0200; // PA9 (GREEN)
          led_state = 2;
        }
        else
        {
          GPIOA->ODR |= 0x0800; // PA11 (BLUE)
          led_state = 0;
        }
      }
      else
      {
        // ---- Reverse: PA11 -> PA9 -> PA7 ----
        if (led_state == 0)
        {
          GPIOA->ODR |= 0x0800; // PA11 (BLUE)
          led_state = 1;
        }
        else if (led_state == 1)
        {
          GPIOA->ODR |= 0x0200; // PA9 (GREEN)
          led_state = 2;
        }
        else
        {
          GPIOA->ODR |= 0x0080; // PA7 (RED)
          led_state = 0;
        }
      }
    }
  }
}

// the modifed verison for handing the rising edge and falling edge
void EXTI4_IRQHandler(void)
{
  if (EXTI->PR & 0x00000010)
  {
    delayMs1(60); // debounce

    // Read pin state (PC4 is active-low)
    if ((GPIOC->IDR & 0x0010) == 0)
    {
      btn_press++;
      btn_held = 1; // pressed
      dir ^= 1;     // flip direction on each new press
    }
    else
    {
      btn_held = 0; // released
    }

    EXTI->PR = 0x00000010; // clear pending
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
  GPIOC->MODER &= ~(0x00000300); // clear
  GPIOC->PUPDR &= ~(0x00000300); // clear
  GPIOC->PUPDR |= (0x00000100);  // set pull-up

  // EXTI4 -> PC4
  SYSCFG->EXTICR[1] &= ~0x000F;
  SYSCFG->EXTICR[1] |= 0x0002;

  // Configure EXTI lines
  EXTI->IMR |= 0x0010;  // unmask lines 4+2
  EXTI->FTSR |= 0x0010; // falling edge

  // initializing EXTI4 for falling and  rising
  EXTI->IMR |= 0x00000010;
  EXTI->FTSR |= 0x00000010; // falling (press, active-low)
  EXTI->RTSR |= 0x00000010; // rising (release)

  // Enable NVIC IRQs
  NVIC_EnableIRQ(EXTI4_IRQn); // PC4

  SysTick_Init();
  __enable_irq();

  while (1)
  {
  }
}