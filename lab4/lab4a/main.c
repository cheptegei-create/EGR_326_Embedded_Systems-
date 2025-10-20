/******************************************************************************
 * Name:    David Cheptegei
 * file:    main.c
 * brief:   Microcontroller program to a keypad.
 *
 * Description:
 * This section of the code initializes and scans a 4x3 (12-key) matrix keypad connected
 * to GPIOC on the STM32. PC0–PC3 are configured as row inputs with internal pull-ups,
 * and PC4–PC6 are configured as columns driven low one at a time for scanning.
 *****************************************************************************/
 
#include "stm32f4xx.h"
#include <stdio.h>

/* ----- Prototypes ----- */
void     keypad_init(void);
void     Systick_Init(void);
void     Systick_Delay(uint32_t ms);
int      Read_Keypad(void);     // returns 0..12 (0 = none)
void     Print_Keys(int num);

/* ----- Globals ----- */
volatile uint32_t systick_ms = 0;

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


/**************************************************************************************************
 * Function: main
 * Description: initialize peripherals and loop scanning keypad
 *************************************************************************************************/
int main(void)
{
    Systick_Init();
    keypad_init();
	  USART2_Init();

    while (1)
    {
        int key = Read_Keypad();   // 0 if none, 1..12 if pressed
        if (key)
        {
            Print_Keys(key);
            /* Wait a bit to avoid re-printing same press (simple extra debounce) */
            Systick_Delay(200);
        }
        Systick_Delay(10); /* small poll delay */
    }
}

/**************************************************************************************************
 * Function: keypad_init
 * Description: Initialize PC0-PC3 as inputs with pull-ups (rows).
 *              PC4-PC6 left as inputs (columns high-Z) initially.
 *************************************************************************************************/
void keypad_init(void)
{
    /* Enable GPIOC clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    /* Reset mode for PC0-PC6 to input (00) */
    GPIOC->MODER &= ~(
        (3u << (0*2)) | (3u << (1*2)) | (3u << (2*2)) | (3u << (3*2)) | /* PC0-PC3 rows */
        (3u << (4*2)) | (3u << (5*2)) | (3u << (6*2))                   /* PC4-PC6 cols */
    );

    /* Enable pull-ups on PC0-PC3 (rows). PUPDR: 01 = pull-up */
    GPIOC->PUPDR &= ~(
        (3u << (0*2)) | (3u << (1*2)) | (3u << (2*2)) | (3u << (3*2))
    );
    GPIOC->PUPDR |= (
        (1u << (0*2)) | (1u << (1*2)) | (1u << (2*2)) | (1u << (3*2))
    );

    /* Leave PC4-PC6 as inputs (high-Z). */
}

/**************************************************************************************************
 * Function: Systick_Init
 * Description: Configure SysTick for 1 ms ticks (assumes SystemCoreClock is set).
 *************************************************************************************************/
void Systick_Init(void)
{
    extern uint32_t SystemCoreClock;
    SysTick->LOAD = (SystemCoreClock / 1000u) - 1u;
    SysTick->VAL  = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
}

/**************************************************************************************************
 * Function: Systick_Delay
 * Description: Delay in ms using SysTick interrupt increment.
 *************************************************************************************************/
void Systick_Delay(uint32_t ms)
{
    uint32_t start = systick_ms;
    while ((systick_ms - start) < ms) { __NOP(); }
}

/**************************************************************************************************
 * Function: Read_Keypad
 * Description: Scans a 4x3 keypad. Returns:
 *              0 if no key pressed,
 *              1..12 for pressed keys (left-to-right, top-to-bottom).
 *************************************************************************************************/
int Read_Keypad(void)
{
    const uint32_t ROW_MASK = 0x0F; /* PC0-PC3 */
    const uint32_t COL_SHIFT = 4;   /* columns start at PC4 */
    uint32_t col, rowbits;
    int found = 0;
    int keynum = 0;

    for (col = 0; col < 3; ++col)
    {
        /* configure PC4+col as output */
        uint32_t mode_mask = (3u << ((col + COL_SHIFT) * 2));
        GPIOC->MODER &= ~mode_mask;
        GPIOC->MODER |=  (1u << ((col + COL_SHIFT) * 2));

        /* drive the column LOW */
        GPIOC->ODR &= ~(1u << (col + COL_SHIFT));

        Systick_Delay(5);

        /* read rows */
        rowbits = GPIOC->IDR & ROW_MASK;

        if (rowbits != ROW_MASK)
        {
            Systick_Delay(15);
            rowbits = GPIOC->IDR & ROW_MASK;
            if (rowbits != ROW_MASK)
            {
                if (rowbits == 0x0E) keynum = (int)(col + 0 + 1);
                else if (rowbits == 0x0D) keynum = (int)(col + 3 + 1);
                else if (rowbits == 0x0B) keynum = (int)(col + 6 + 1);
                else if (rowbits == 0x07) keynum = (int)(col + 9 + 1);
                else keynum = 0;

                while ((GPIOC->IDR & ROW_MASK) != ROW_MASK)
                {
                    Systick_Delay(5);
                }
                Systick_Delay(10);
                found = 1;
            }
        }

        /* restore to input */
        GPIOC->MODER &= ~(1u << ((col + COL_SHIFT) * 2));

        if (found) break;
    }

    return keynum;
}

/**************************************************************************************************
 * Function: Print_Keys
 * Description: Print the pressed key to console using printf.
 *************************************************************************************************/
void Print_Keys(int num)
{
    char c = '?';
    if (num >= 1 && num <= 9) c = '0' + (char)num;
    else if (num == 10) c = '*';
    else if (num == 11) c = '0';
    else if (num == 12) c = '#';

    printf("Key: %c (num=%d)\r\n", c, num);
}

/**************************************************************************************************
 * SysTick Handler
 * increments global tick counter
 *************************************************************************************************/
void SysTick_Handler(void)
{
    systick_ms++;
}
