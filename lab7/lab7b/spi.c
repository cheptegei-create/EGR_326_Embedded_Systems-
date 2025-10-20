/*  Author: Jacob Clarey
 *  Date: 10/9/23
 *  Description: This is the header file for spi transmission functions.
 *  Notes:
 */

#include "spi.h"

/*******************************************************************************/
//                          USER FUNCTION DEFINITIONS
/*******************************************************************************/
void SPI_Init(void)
{
    SPI_GPIO();

   //    NEEDS CR1 and CR2 defined
   //    CR1->  Master mode, MSB transmit first, Bit8,9=1
   //    CR1-> Full Duplex, 8-bit data
   // CR2= 0 
	
   /* Ensure I2S mode is off */
   SPI1->I2SCFGR &= ~(1u << 11);
	
	 SPI_Disable();
	
	SPI1->CR1 = 0;
  SPI1->CR1 |= (1u << 2);              /* MSTR */
  SPI1->CR1 |= (3u << 3);              /* BR=011 => /16 */
  SPI1->CR1 |= (1u << 9) | (1u << 8);  /* SSM | SSI */
	
	/* CR2: optional TXEIE/RXNEIE=0, SSOE=0; leave 0 */
    SPI1->CR2 = 0;


    SPI_Enable();
}

void SPI_GPIO(void)
{
	//define PIN setup for SCK, MOSI, MISO, CS_GPIO
RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
	
//Push button initialization for PB0
PB_GPIO->MODER  &= ~(3u << (PB_PIN * 2)); //SET AS INPUT
PB_GPIO->PUPDR   &= ~(3u << (PB_PIN * 2));
PB_GPIO->PUPDR   |= (1u << (PB_PIN * 2)); // SET AS PULL-UP

// PB6 SCK, PB4 MOSI
SCK_GPIO->MODER  &= ~(3u << (SCK_PIN * 2));
SCK_GPIO->MODER  |=  (2u << (SCK_PIN * 2));
//MISO_GPIO->MODER &= ~(3u << (MISO_PIN * 2));
//MISO_GPIO->MODER |=  (2u << (MISO_PIN * 2));
MOSI_GPIO->MODER &= ~(3u << (MOSI_PIN * 2));
MOSI_GPIO->MODER |=  (2u << (MOSI_PIN * 2));
CS_GPIO->MODER  &= ~(3u << (CS_PIN * 2));
CS_GPIO->MODER  |=  (1u << (CS_PIN * 2)); /* output */
CS_GPIO->PUPDR   &= ~(3u << (CS_PIN * 2));
CS_GPIO->PUPDR   |= (3u << (CS_PIN * 2));
CS_GPIO->OSPEEDR |= (3u << (CS_PIN * 2));
CS_GPIO->OTYPER  &= ~(1u << CS_PIN);
	
GPIOB->AFR[0] &= ~((0xFu << (SCK_PIN  * 4)) |
                  (0xFu << (MISO_PIN * 4)) |
                  (0xFu << (MOSI_PIN * 4)));
GPIOB->AFR[0] |=  ((5u   << (SCK_PIN  * 4)) |
                  (5u   << (MISO_PIN * 4)) |
                  (5u   << (MOSI_PIN * 4)));

GPIOB->PUPDR   &= ~((3u << (SCK_PIN * 2)) | (3u << (MISO_PIN * 2)) | (3u << (MOSI_PIN * 2)));

 CS_High();

}

void SPI_Disable(void)
{
   //disable SPI in CR1 register
	SPI1->CR1 &= ~(1u << 6); /* SPE = 0 */
}

void SPI_Enable(void)
{
   // enable SPI in CR1 register
	SPI1->CR1 |= (1u << 6);  /* SPE = 1 */
}

void SPI_Transmit(uint8_t *data, uint8_t size)
{
    uint8_t i = 0;
		
		CS_Low();
	
    while (i < size)
    {
        while (!(SPI1->SR & 0x2))
        {
        }
        SPI1->DR = data[i];
        i++;
    }

    while (!(SPI1->SR & 0x2))
    {
    }
    while (SPI1->SR & 0x80)
    {
    }
		
		(void)SPI1->DR; /* clear OVR if any */
    (void)SPI1->SR;


//    uint8_t temp = SPI1->DR;
//    temp = SPI1->SR;
}

void CS_Low(void)
{
    CS_GPIO->ODR &= ~(1 << CS_PIN);
}

void CS_High(void)
{
    CS_GPIO->ODR |= 1 << CS_PIN;
}

void SysTick_Init(void)
{
    SysTick->CTRL = 0;
    SysTick->LOAD = 0x00FFFFFF;
    SysTick->VAL = 0;
    SysTick->CTRL |= 5;
}


void delayMS(uint16_t n)
{
    SysTick->LOAD = ((n * 16000) - 1);
    SysTick->VAL = 0;
    while ((SysTick->CTRL & 0x00010000) == 0)
    {
    }
}


/*******************************************************************************/
/*******************************************************************************/

/* EOF */
