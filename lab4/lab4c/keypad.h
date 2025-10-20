/***************************************************************************

***************************************************************************/


#ifndef keypad_h
#define keypad_h
#include "stm32f4xx.h"
#include "stdio.h"
#include "stdlib.h"
#include "math.h"

/* ----- Prototypes ----- */
void     keypad_init(void);
void     Systick_Init(void);
void     Systick_Delay(uint32_t ms);
int      Read_Keypad(void);     // returns 0..12 (0 = none)
void     Print_Keys(int num);
void 		 USART2_Tera_Init(void);
int 		 fputc(int ch, FILE *f);
void I2C_Init(void);
void I2C_Write(uint8_t addr, uint8_t reg, uint8_t data);
uint8_t I2C_Read(uint8_t addr, uint8_t reg);
void USART2_Init(void);
void USART2_Write(int ch);
int USART2_Read(void);
void USART2_Print(const char *s);
uint8_t getDigit(void);
uint8_t getTwoDigitsBCD(const char* prompt);
void setTimeDate(void);
uint8_t fromBCD(uint8_t val);
void print_data(void);
		

#endif