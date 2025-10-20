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


// ---------- Constants ----------
#define SYSCLK_FREQ       0x00F42400UL   // 16,000,000 Hz
#define SOUND_SPEED_CM_US 0.0343f         // in cm per microsecond (approx 343 m/s => 0.0343 cm/us)
#define TIMEOUT_US        30000UL         // 30 ms timeout (~ max range ~5 meters)

// ---------- SysTick for delays ----------
void SysTick_Init(void) {
    SysTick->LOAD = (SYSCLK_FREQ/1000000) - 1;  // 1 µs tick
    SysTick->VAL  = 0x0;
    SysTick->CTRL = 0x5;   // enable (processor clock), no interrupt
}

void delay_us(uint32_t us) {
    for (uint32_t i = 0; i < us; i++) {
        while ((SysTick->CTRL & 0x10000) == 0);
    }
}

void delay_ms(uint32_t ms) {
    for (uint32_t i = 0; i < ms; i++) {
        delay_us(1000);
    }
}

// ---------- TIM3 Input Capture for Echo on PA6 ----------
void TIM3_IRQHandler(void) {
    if (TIM3->SR & 0x2) {  // CC1IF flag
        if (edge == 0) {
            rise = TIM3->CCR1;
            TIM3->CCER |= 0x2;     // set CC1P for falling edge
            edge = 1;
        } else {
            fall = TIM3->CCR1;
            if (fall >= rise) {
                pulseWidth = fall - rise;
            } else {
                pulseWidth = (TIM3->ARR - rise) + fall;
            }
            TIM3->CCER &= ~0x2;     // back to capturing rising
            edge = 0;
            captureDone = 1;
        }
        TIM3->SR &= ~0x2;          // clear CC1IF
    }
}

void TIM3_Init(void) {
    RCC->AHB1ENR |= 0x1;             // GPIOA clock enable

    // Configure PA6 as AF2 (TIM3_CH1)
    GPIOA->MODER &= ~0x00003000;     // clear bits for PA6
    GPIOA->MODER |=  0x00002000;     // AF mode
    GPIOA->AFR[0] &= ~0x0F000000;
    GPIOA->AFR[0] |=  0x02000000;     // AF2

    RCC->APB1ENR |= 0x2;              // enable TIM3 clock

    TIM3->PSC = 0xF;                  // prescaler = 16-1 ? 1 MHz ? 1 us tick
    TIM3->ARR = 0xFFFF;               // max
    TIM3->CCMR1 = 0x41;               // input capture on TI1
    TIM3->CCER  = 0x1;                // capture rising edge
    TIM3->DIER |= 0x2;                // enable CC1 IE
    TIM3->CR1  |= 0x1;                // enable counter

    NVIC_EnableIRQ(TIM3_IRQn);
}

// ---------- GPIOA0 for TRIG ----------
void GPIOA0_Init(void) {
    RCC->AHB1ENR |= 0x1;              // GPIOA clock
    GPIOA->MODER &= ~0x3;             // clear mode for PA0
    GPIOA->MODER |=  0x1;             // PA0 ? general purpose output
}

void sendTrigPulse(void) {
    GPIOA->ODR &= ~0x1;               // ensure low
    delay_us(2);
    GPIOA->ODR |=  0x1;               // high
    delay_us(10);                     // 10 µs pulse
    GPIOA->ODR &= ~0x1;               // low
}

// ---------- Main ----------
int main(void) {
    SysTick_Init();
    GPIOA0_Init();
    TIM3_Init();
	
	USART2_Init();
printf("USART2 ready...\r\n");

    while (1) {
        captureDone = 0;

        sendTrigPulse();

        uint32_t elapsed = 0;
        // Wait until captureDone or timeout
        while (!captureDone && elapsed < TIMEOUT_US) {
            delay_us(1);
            elapsed++;
        }

        if (!captureDone) {
            // timeout: no echo
            distance_cm = 0xFFFFFFFF;  // or some sentinel value
        } else {
            // pulseWidth is in microseconds
            // Distance (one way) = (pulseWidth / 2) * SOUND_SPEED_CM_US
            // Because echo is round trip
            // To avoid floating point, approximate:
            // distance_cm = (pulseWidth * 343) / (2 * 10000) ˜ (pulseWidth * 343) / 20000
            // But using the SOUND_SPEED_CM_US float:
            float dist = (pulseWidth / 2.0f) * SOUND_SPEED_CM_US;
            distance_cm = (uint32_t)(dist + 0.5f);
        }
				
				printf("Distance = %lu cm\r\n", distance_cm);

        // For debugging: watch distance_cm in debugger
        delay_ms(2000);
    }
}