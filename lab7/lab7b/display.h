/*  Author: David Cheptegei
 *  Date: 10/9/23
 *  Description: This is the source file for spi transmission functions.
 *  Notes:
 */

#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include <stm32f446xx.h>

/*******************************************************************************/
//                          USER DEFINES
/*******************************************************************************/


/*******************************************************************************/
/*******************************************************************************/

/*******************************************************************************/
//                           USER STRUCT DEFINITIONS
/*******************************************************************************/

/*******************************************************************************/
/*******************************************************************************/

/*******************************************************************************/
//                          USER FUNCTION PROTOTYPE
/*******************************************************************************/
/// @brief Dsplay the button press counter
void show_press_counter_last4(uint32_t val);

/// @brief Prints zeros to the addresses of unused segments
void seg_fill_all_zero(void);

///// @brief Transmits data over SPI1 line
///// @param data is data byte array to transmit
///// @param size is length of data byte array
//void SPI_Transmit(uint8_t *data, uint8_t size);

///// @brief Pulls chip select I/O line low
//void CS_Low(void);

///// @brief Pulls chip select I/O line high
//void CS_High(void);

///// @brief Delay function
//void delayMS(uint16_t n);

/// @brief Handles the timer display on the 7-seg LED
void show_step(uint8_t step);
/*******************************************************************************/
/*******************************************************************************/

#endif

/* EOF */