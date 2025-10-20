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
//#include "keypad.h"


#include "stm32f4xx.h"
#include "keypad.h"

// Global or static file-scope is fine:
static uint8_t phase = 0;  // 0..3
//int counter = 0;
//int pressed = 0;

#define BIT_IN1 (1u<<0)  // PA0 -> IN1 (A+)
#define BIT_IN2 (1u<<1)  // PA1 -> IN2 (A-)
#define BIT_IN3 (1u<<2)  // PA2 -> IN3 (B+)
#define BIT_IN4 (1u<<3)  // PA3 -> IN4 (B-)

//#define BIT_A_PLUS  (1u<<2)   // IN3
//#define BIT_A_MINUS (1u<<3)   // IN4
//#define BIT_B_PLUS  (1u<<0)   // IN1
//#define BIT_B_MINUS (1u<<1)   // IN2


/* If rotation is wrong, swap these two lines first to flip B polarity: */
// #define BIT_B_PLUS  BIT_IN4
// #define BIT_B_MINUS BIT_IN3
#define BIT_A_PLUS  BIT_IN1
#define BIT_A_MINUS BIT_IN2
#define BIT_B_PLUS  BIT_IN3
#define BIT_B_MINUS BIT_IN4

// --- Function prototypes ---
void GPIO_Init(void);
void Stepper_Step(int step);
void Stepper_StepForward(int steps);
void Stepper_StepBackward(int steps);
//void delay_ms(uint32_t ms);

// Bit order: [IN4 IN3 IN2 IN1]  = [PA3 PA2 PA1 PA0]
// Full-step (2-phase ON) sequence: 0x5, 0x6, 0xA, 0x9
static const uint8_t fullStepSequence[4] = {
  (BIT_A_PLUS | BIT_B_PLUS),
  (BIT_A_MINUS| BIT_B_PLUS),
  (BIT_A_MINUS| BIT_B_MINUS),
  (BIT_A_PLUS | BIT_B_MINUS),
};
static void coil_test(void){
    const uint8_t p[] = {
        BIT_IN1,   // A+
        BIT_IN2,   // A-
        BIT_IN3,   // B+
        BIT_IN4    // B-
    };
    for (int i = 0; i < 4; i++) {
        GPIOA->BSRR = (0x0F<<16) | (p[i] & 0x0F);
        Systick_Delay(700);
    }
    GPIOA->BSRR = (0x0F<<16); // all off
}

int btn_press(void)
{
    static uint8_t was_down = 0;                 // remembers last sample
    uint8_t down = ((GPIOB->IDR & 0x0001) == 0); // PB0 active-low

    if (down) {
        Systick_Delay(15);                       // debounce
        if ((GPIOB->IDR & 0x0001) == 0) {        // still down?
            if (!was_down) {                     // edge: released -> pressed
                was_down = 1;
                return 1;                        // <-- ONE-SHOT edge
            }
        }
    } else {
        was_down = 0;                            // released
    }
    return 0;
}


int main(void)
{
    GPIO_Init();  // Set up GPIO for stepper pins
		I2C_Init();
		Systick_Init();
	  coil_test();

    int dir = 0;          // 0 = forward first, 1 = backward

    while (1) {
        if (btn_press()) {                 // <-- ONLY run on button press
            if (dir == 0) {
                Stepper_StepForward(70);
                dir = 1;
            } else {
                Stepper_StepBackward(70);
                dir = 0;
            }
        }
        // otherwise do nothing (motor idle)
    }
}


/*******************************************************************************
 *                              GPIO_Init
 * Configure PA0–PA3 as push-pull outputs for controlling the stepper motor.
 *******************************************************************************/
void GPIO_Init(void)
{
    // 1. Enable clock for GPIOA
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    // 2. Set PA0–PA3 as General Purpose Output Mode (MODER = 01)
    GPIOA->MODER &= ~(0xFF);      // clear bits for PA0–PA3
    GPIOA->MODER |=  (0x55);      // set output mode for PA0–PA3

    // 3. Push-pull output, low speed
    GPIOA->OTYPER &= ~(0x0F);
    GPIOA->OSPEEDR &= ~(0xFF);
}

/*******************************************************************************
 *                              Stepper_Step
 * Apply one of the 4 coil activation patterns to the motor.
 * Each bit corresponds to one motor input pin.
 *******************************************************************************/
static inline void GPIOA_write_lower4(uint8_t pattern){
    GPIOA->BSRR = (0x0F<<16) | (pattern & 0x0F);  // atomic update
}
void Stepper_Step(int s){ GPIOA_write_lower4(fullStepSequence[s & 3]); }

/*******************************************************************************
 *                              Stepper_StepForward
 * Steps the motor forward (1?2?3?4?1 ...).
 *******************************************************************************/
void Stepper_StepForward(int steps)
{
    for (int i = 0; i < steps; i++) {
        Stepper_Step(phase);
        phase = (phase + 1) & 3;   // advance 0?1?2?3?0
			if (btn_press()) return;    
        Systick_Delay(10);
    }
}

/*******************************************************************************
 *                              Stepper_StepBackward
 * Steps the motor backward (4?3?2?1 ...).
 *******************************************************************************/
void Stepper_StepBackward(int steps)
{
    for (int i = 0; i < steps; i++) {
        Stepper_Step(phase);
        phase = (phase + 3) & 3;   // subtract 1 modulo 4
			if (btn_press()) return;    
        Systick_Delay(10);
    }

}

/*******************************************************************************
 *                              delay_ms
 * Simple blocking delay using SysTick (approximate).
 *******************************************************************************/
//void delay_ms(uint32_t ms)
//{
//    SysTick->LOAD = (SystemCoreClock / 1000) - 1;  // 1ms tick
//    SysTick->VAL = 0;
//    SysTick->CTRL = 5;  // enable SysTick, no interrupt

//    for (uint32_t i = 0; i < ms; i++)
//    {
//        while ((SysTick->CTRL & 0x10000) == 0);  // wait for COUNTFLAG
//    }
//    SysTick->CTRL = 0;  // disable SysTick
//}
