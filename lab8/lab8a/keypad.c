#include "keypad.h"

//Variable Declaration
volatile int prefix = 0;

/* ----- Globals ----- */
volatile uint32_t systick_ms = 0;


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

        Systick_Delay(1);

        /* read rows */
        rowbits = GPIOC->IDR & ROW_MASK;

        if (rowbits != ROW_MASK)
        {
            Systick_Delay(1);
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
                    Systick_Delay(1);
                }
                Systick_Delay(1);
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

void I2C_Init(void) {
    //Motor input initialization PA0-PA3
//		RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;  // Enable GPIOA clock
//		GPIOA->MODER &= ~0x000000FF; // Clearing pin 0-3
//		GPIOB->MODER |=  0x00000055; // Setting pin 0-3 as outputs
	
//		 // 3. Push-pull output, low speed
//    GPIOA->OTYPER &= ~(0x0F);
//    GPIOA->OSPEEDR &= ~(0xFF);
		
	
		RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;   // Enable I2C1 clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;  // Enable GPIOB clock
	
		//iNITIALIZING PB0 for my button
		GPIOB->MODER &= ~0x00000003; // Clearing pin 0
		GPIOB->PUPDR &= ~0x00000003; // Clearing pin 0
	  GPIOB->PUPDR |= 0x00000001; // Setting pin 0 as a pull-up

    // Configure PB8 (SCL) and PB9 (SDA) for alternate function
    GPIOB->MODER &= ~0x000F0000;
    GPIOB->MODER |=  0x000A0000;
		
		GPIOB->OTYPER |= 0x0100 | 0x0200;         // open-drain

    GPIOB->AFR[1] |= (4 << ((8-8)*4)) | (4 << ((9-8)*4)); // AF4

    // Configure I2C
	// Reset and configure I2C1
    I2C1->CR1 = I2C_CR1_SWRST;

    I2C1->CR1 = 0;
    I2C1->CR2 = 16;       // APB1 clock = 16 MHz
    I2C1->CCR = 80;       // 100 kHz I2C clock
    I2C1->TRISE = 17;
    I2C1->CR1 |= I2C_CR1_PE;
}

void I2C_Write(uint8_t addr, uint8_t reg, uint8_t data) {
	
    I2C1->CR1 |= I2C_CR1_START;             // Generate START
    while (!(I2C1->SR1 & I2C_SR1_SB));      // Wait for start bit

    I2C1->DR = addr << 1;                   // Send address + write
    while (!(I2C1->SR1 & I2C_SR1_ADDR));    // Wait for address sent
    (void) I2C1->SR2;                       // Clear ADDR flag

    while (!(I2C1->SR1 & I2C_SR1_TXE));     // Wait for TXE
		I2C1->DR = reg; 												// send register
    I2C1->DR = data;                        // Send data

    while (!(I2C1->SR1 & I2C_SR1_BTF));     // Wait for transfer finished
    I2C1->CR1 |= I2C_CR1_STOP;              // Generate STOP
}

uint8_t I2C_Read(uint8_t addr, uint8_t reg) {
    uint8_t data;

    // START + Write
    I2C1->CR1 |= I2C_CR1_START;
    while (!(I2C1->SR1 & I2C_SR1_SB));
    I2C1->DR = (addr << 1); // write mode
    while (!(I2C1->SR1 & I2C_SR1_ADDR));
    (void) I2C1->SR2;
    
    while (!(I2C1->SR1 & I2C_SR1_TXE));
    I2C1->DR = reg; // send register pointer
    while (!(I2C1->SR1 & I2C_SR1_BTF));

    // Repeated START + Read
    I2C1->CR1 |= I2C_CR1_START;
    while (!(I2C1->SR1 & I2C_SR1_SB));
    I2C1->DR = (addr << 1) | 1; // read mode
    while (!(I2C1->SR1 & I2C_SR1_ADDR));
    (void) I2C1->SR2;

    I2C1->CR1 &= ~I2C_CR1_ACK; // single byte
    while (!(I2C1->SR1 & I2C_SR1_RXNE));
    data = I2C1->DR;
    I2C1->CR1 |= I2C_CR1_STOP;

    return data;
}

// ----------------- USART2 Debug -----------------
void USART2_Init(void) {
    RCC->AHB1ENR |= 0x1;       // GPIOA
    RCC->APB1ENR |= (1 << 17); // USART2

    // PA2 = USART2_TX (AF7)
    GPIOA->MODER &= ~(0x3 << (2 * 2));
    GPIOA->MODER |= (0x2 << (2 * 2));
    GPIOA->AFR[0] &= ~(0xF << (2 * 4));
    GPIOA->AFR[0] |= (0x7 << (2 * 4));

    // Configure USART2: 115200 baud, 8N1
    USART2->BRR = 16000000 / 115200;  // if APB1 = 42 MHz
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

void USART2_Write(int ch) {
    while (!(USART2->SR & USART_SR_TXE));
    USART2->DR = (ch & 0xFF);
}

int USART2_Read(void) {
    while (!(USART2->SR & USART_SR_RXNE));
    return USART2->DR;
}

void USART2_Print(const char *s) {
    while (*s) USART2_Write(*s++);
}

float readTemperature(void)
{
    uint8_t msb = I2C_Read(0x68, 0x11);   // Temperature MSB
    uint8_t lsb = I2C_Read(0x68, 0x12);   // Temperature LSB

    // MSB is signed (two’s complement)
    int8_t temp_int = (int8_t) msb;

    // LSB bits 7 and 6 are fractional (0.25 °C steps)
    float temp_frac = (lsb >> 6) * 0.25f;

    return (float)temp_int + temp_frac;
}

// --- Helper: convert BCD to decimal ---
uint8_t fromBCD(uint8_t val)
{
    return ((val >> 4) * 10) + (val & 0x0F);
}

// Printing data to the USART

void print_data(void) {
	int key = Read_Keypad();
	
	
					
		uint8_t slave_addr = 0x68;   // Example I2C device address
		uint8_t secreg   = 0x00;
		uint8_t minreg   = 0x01;
    uint8_t hourreg  = 0x02;
    uint8_t dayreg   = 0x04;
    uint8_t monthreg = 0x05;
    uint8_t yearreg  = 0x06;
	
	
	
		if (key == 12) {
			prefix = 12;
			} else if (key == 10) {
				prefix = 10;
			} else {
				
			}
	
	
	   if (prefix == 12)
       {
				 //Print_Keys(key);
            // --- Read from RTC ---
            uint8_t sec_bcd   = I2C_Read(slave_addr, secreg);
            uint8_t min_bcd   = I2C_Read(slave_addr, minreg);
            uint8_t hour_bcd  = I2C_Read(slave_addr, hourreg);
            uint8_t day_bcd   = I2C_Read(slave_addr, dayreg);
            uint8_t month_bcd = I2C_Read(slave_addr, monthreg);
            uint8_t year_bcd  = I2C_Read(slave_addr, yearreg);

            // --- Convert BCD to decimal ---
            uint8_t sec   = fromBCD(sec_bcd);
            uint8_t min   = fromBCD(min_bcd);
            uint8_t hour  = fromBCD(hour_bcd & 0x3F); // strip 24-hour format bits
            uint8_t day   = fromBCD(day_bcd);
            uint8_t month = fromBCD(month_bcd & 0x1F); // strip century bit
            uint8_t year  = fromBCD(year_bcd);
				 
				 
				 
						if ((key == 11)&&(prefix == 12)){
							
							//Print_Keys(key);
            // --- Print formatted time/date ---
            char buf[64];
            sprintf(buf, "%02u/%02u/20%02u\r\n", 
                    month, day, year);
            USART2_Print(buf);
						prefix = 0;   // reset
					} else if ((key == 1)&&(prefix == 12)) {
						//Print_Keys(key);
						// --- Print formatted time/date ---
            char buf[64];
            sprintf(buf, "%02u:%02u:%02u\r\n", 
                    hour, min, sec);
            USART2_Print(buf);
						prefix = 0;   // reset
					}
       }
        else if (prefix == 10)
			
        {
					//Print_Keys(key);
					if ((key == 2)&& (prefix == 10)) {
						//Print_Keys(key);
				// '2' key ? temperature option
        float tempC = readTemperature();
        char buf[32];
        sprintf(buf, "Temperature: %.2f degC\r\n", tempC);
        USART2_Print(buf);
						prefix = 0;   // reset
					}
        }
}

