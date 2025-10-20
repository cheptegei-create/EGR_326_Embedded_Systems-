#include "stm32f4xx.h"
#include <stdio.h>

// ---------- Globals ----------
volatile uint32_t rise = 0;
volatile uint32_t fall = 0;
volatile uint32_t pulseWidth = 0;
volatile unsigned long distance_cm = 0;
volatile uint8_t edge = 0;
volatile uint8_t captureDone = 0;

// ---- USART2 Init ----
void USART2_Init(void)
{
    RCC->AHB1ENR |= 0x1;       // GPIOA
    RCC->APB1ENR |= (1 << 17); // USART2

    // PA2 = USART2_TX (AF7)
    GPIOA->MODER &= ~(0x3 << (2 * 2));
    GPIOA->MODER |= (0x2 << (2 * 2));
    GPIOA->AFR[0] &= ~(0xF << (2 * 4));
    GPIOA->AFR[0] |= (0x7 << (2 * 4));

    // Configure USART2: 115200 baud, 8N1
    USART2->BRR = (16000000 / 115200);
    USART2->CR1 = 0x0008;  // TE=1
    USART2->CR1 |= 0x2000; // UE=1
}

// ---- Retarget printf ----
int fputc(int ch, FILE *f)
{
    while (!(USART2->SR & 0x80))
        ; // wait until TXE=1
    USART2->DR = (ch & 0xFF);
    return ch;
}

// ---------- Constants ----------
#define SYSCLK_FREQ 16000000UL    // 16 MHz
#define SOUND_SPEED_CM_US 0.0343f // cm per µs
#define TIMEOUT_US 30000UL        // ~30 ms timeout

// ---------- SysTick for delays ----------
void SysTick_Init(void)
{
    SysTick->LOAD = (SYSCLK_FREQ / 1000000) - 1; // 1 µs tick
    SysTick->VAL = 0x0;
    SysTick->CTRL = 0x5; // enable, no interrupt
}

void delay_us(uint32_t us)
{
    for (uint32_t i = 0; i < us; i++)
    {
        while ((SysTick->CTRL & 0x10000) == 0)
            ;
    }
}

void delay_ms(uint32_t ms)
{
    for (uint32_t i = 0; i < ms; i++)
    {
        delay_us(1000);
    }
}

// ---------- TIM3 Input Capture for Echo on PA6 ----------
void TIM3_IRQHandler(void)
{
    if (TIM3->SR & 0x2)
    { // CC1IF flag
        if (edge == 0)
        {
            rise = TIM3->CCR1;
            TIM3->CCER |= 0x2; // capture falling
            edge = 1;
        }
        else
        {
            fall = TIM3->CCR1;
            if (fall >= rise)
            {
                pulseWidth = fall - rise;
            }
            else
            {
                pulseWidth = (TIM3->ARR - rise) + fall;
            }
            TIM3->CCER &= ~0x2; // back to rising
            edge = 0;
            captureDone = 1;
        }
        TIM3->SR &= ~0x2; // clear flag
    }
}

void TIM3_Init(void)
{
    RCC->AHB1ENR |= 0x1; // GPIOA clock

    // PA6 = TIM3_CH1 (AF2)
    GPIOA->MODER &= ~0x00003000;
    GPIOA->MODER |= 0x00002000;
    GPIOA->AFR[0] &= ~0x0F000000;
    GPIOA->AFR[0] |= 0x02000000;

    RCC->APB1ENR |= 0x2; // TIM3 clock

    TIM3->PSC = 16 - 1; // 1 µs tick
    TIM3->ARR = 0xFFFF;
    TIM3->CCMR1 = 0x41; // input capture TI1
    TIM3->CCER = 0x1;   // rising edge
    TIM3->DIER |= 0x2;  // CC1 interrupt
    TIM3->CR1 |= 0x1;   // enable

    NVIC_EnableIRQ(TIM3_IRQn);
}

// ---- TIM2 PWM on PA5 ----
void TIM2_PWM_Init(void)
{
    RCC->AHB1ENR |= (1 << 0); // GPIOA clock
    RCC->APB1ENR |= (1 << 0); // TIM2 clock

    // PA5 = TIM2_CH1 (AF1)
    GPIOA->MODER &= ~(3 << (5 * 2));
    GPIOA->MODER |= (2 << (5 * 2));
    GPIOA->AFR[0] &= ~(0xF << (5 * 4));
    GPIOA->AFR[0] |= (1 << (5 * 4));

    TIM2->PSC = 16 - 1;   // 1 MHz
    TIM2->ARR = 1000 - 1; // 1 kHz PWM
    TIM2->CCMR1 = 0x60;   // PWM mode 1
    TIM2->CCER = 1;       // enable CH1
    TIM2->CCR1 = 0;       // off initially
    TIM2->CR1 = 1;        // start
}

// ---------- GPIOA0 for TRIG ----------
void GPIOA0_Init(void)
{
    RCC->AHB1ENR |= 0x1;
    GPIOA->MODER &= ~0x3;
    GPIOA->MODER |= 0x1; // PA0 output
}

void sendTrigPulse(void)
{
    GPIOA->ODR &= ~0x1;
    delay_us(2);
    GPIOA->ODR |= 0x1;
    delay_us(10);
    GPIOA->ODR &= ~0x1;
}

// ---------- Main ----------
int main(void)
{
    SysTick_Init();
    GPIOA0_Init();
    TIM3_Init();
    TIM2_PWM_Init();
    USART2_Init();

    // printf("Part II Lab Start...\r\n");

    while (1)
    {

        captureDone = 0;
        sendTrigPulse();

        uint32_t elapsed = 0;
        while (!captureDone && elapsed < TIMEOUT_US)
        {
            delay_us(1);
            elapsed++;
        }

        if (!captureDone)
        {
            distance_cm = 0xFFFFFFFF;
        }
        else
        {
            float dist = (pulseWidth / 2.0f) * SOUND_SPEED_CM_US;
            distance_cm = (uint32_t)(dist + 0.5f);
        }

        // Convert to inches
        uint32_t distance_in = (uint32_t)(distance_cm / 2.54f + 0.5f);

        // Print
        if (distance_cm == 0xFFFFFFFF)
        {
            printf("Out of range\r\n");
        }
        else
        {
            printf("Distance = %lu cm (%lu in)\r\n", distance_cm, distance_in);
        }

        // LED brightness logic
        if (distance_cm == 0xFFFFFFFF || distance_in >= 10)
        {
            TIM2->CCR1 = 0; // LED off
        }
        else if (distance_in <= 1)
        {
            // Blink at 4 Hz (125 ms ON, 125 ms OFF)
            TIM2->CCR1 = 1000; // full brightness
            delay_ms(125);
            TIM2->CCR1 = 0;
            delay_ms(125);
        }
        else
        {
            // Inverted mapping: closer = brighter, farther = dimmer
            uint32_t duty = (10 - distance_in) * 100;
            if (duty > 1000)
                duty = 1000;
            TIM2->CCR1 = duty;
            delay_ms(200);
        }
    }
}