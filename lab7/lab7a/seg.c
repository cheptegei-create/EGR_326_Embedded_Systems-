/*  Author: David Cheptegei
 *  Date: 10/9/23
 *  Description: This is the source file for spi transmission functions.
 *  Notes:
 */
#include "seg.h"
#include "spi.h"

// MAX7219: Write 16 bits (address + data)
/*******************************************************************************/
void MAX7219_Write(uint8_t address, uint8_t data)
{
    uint8_t frame[2];
    frame[0] = address;
    frame[1] = data;

    CS_Low();                       // Select MAX7219
    SPI_Transmit(frame, 2);         // Send 16 bits total
    CS_High();                      // Latch data on rising edge
}

void SEG_Init(void){
// Proper initialization
    MAX7219_Write(0x0C, 0x00);  // Shutdown = 0 (off)
    MAX7219_Write(0x0F, 0x00);  // Test mode off
    MAX7219_Write(0x09, 0x00);  // No decode
    MAX7219_Write(0x0A, 0x03);  // Low brightness
    MAX7219_Write(0x0B, 0x07);  // Show all 8 digits
    MAX7219_Write(0x0C, 0x01);  // Normal operation
	for (uint8_t addr = 0x01; addr <= 0x08; addr++) {
//		delayMS(150);
	//blank the rest
    MAX7219_Write(addr, 0x00);
}
}


