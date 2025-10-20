#include "keypad.h"

/* ----- Globals ----- */
volatile uint32_t systick_ms = 0;

// ---- USART2 Init ----
void USART2_Tera_Init(void)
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

void I2C_Init(void) {
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;   // Enable I2C1 clock
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;  // Enable GPIOB clock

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

    I2C1->CR1 |= I2C_CR1_START;             // Generate START
    while (!(I2C1->SR1 & I2C_SR1_SB));      // Wait for start bit

    I2C1->DR = (addr << 1) | 1;             // Send address + read
    while (!(I2C1->SR1 & I2C_SR1_ADDR));    // Wait for address sent
    (void) I2C1->SR2;                       // Clear ADDR flag
	
		while (!(I2C1->SR1 & I2C_SR1_TXE));     // Wait for TXE
		I2C1->DR = reg; 												// send register

		while (!(I2C1->SR1 & I2C_SR1_BTF));     // Wait for transfer finished
	
		I2C1->CR1 |= I2C_CR1_START;             // Generate START
    while (!(I2C1->SR1 & I2C_SR1_SB));      // Wait for start bit

    I2C1->DR = (addr << 1) | 1;             // Send address + read
    while (!(I2C1->SR1 & I2C_SR1_ADDR));    // Wait for address sent
    (void) I2C1->SR2;                       // Clear ADDR flag

    if (0) I2C1->CR1 |= I2C_CR1_ACK;
    else     I2C1->CR1 &= ~I2C_CR1_ACK;

    while (!(I2C1->SR1 & I2C_SR1_RXNE));    // Wait for data
    data = I2C1->DR;                        // Read data

    return data;
}

// ----------------- USART2 Debug -----------------
void USART2_Init(void) {
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;    // Enable GPIOA clock
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;   // Enable USART2 clock

    // PA2 -> TX (AF7), PA3 -> RX (AF7)
    GPIOA->MODER &= ~((3 << (2*2)) | (3 << (3*2)));
    GPIOA->MODER |=  (2 << (2*2)) | (2 << (3*2));  // AF mode
    GPIOA->AFR[0] |= (7 << (2*4)) | (7 << (3*4));  // AF7

    USART2->BRR = 0x8B; // 115200 baud @ 16 MHz PCLK1
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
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

uint8_t getDigit(void)
{
    uint8_t key = 0;

    // Wait until a valid key is pressed
    while(key == 0)
    {
        key = Read_Keypad();
    }

    // Remap "11" to digit 0
    if(key == 11)
        return 0;

    return key;
}

// --- Read two digits and return BCD ---
uint8_t getTwoDigitsBCD(const char* prompt)
{
    USART2_Print(prompt);

    uint8_t tens = getDigit();
    uint8_t ones = getDigit();

    uint8_t val = tens * 10 + ones;
    return ((val / 10) << 4) | (val % 10);
}

void setTimeDate(void)
{
    uint8_t addr = 0x68;   // Example I2C device address
		uint8_t secreg   = 0x00;
		uint8_t minreg   = 0x01;
    uint8_t hourreg  = 0x02;
    uint8_t dayreg   = 0x04;
    uint8_t monthreg = 0x05;
    uint8_t yearreg  = 0x06;

    // --- Get all fields ---
    uint8_t set_seconds = getTwoDigitsBCD("Enter Seconds (tens then ones)\r\n");
    uint8_t set_minutes = getTwoDigitsBCD("Enter Minutes (tens then ones)\r\n");
    uint8_t set_hours   = getTwoDigitsBCD("Enter Hours (tens then ones)\r\n");
    uint8_t set_day     = getTwoDigitsBCD("Enter Day (tens then ones)\r\n");
    uint8_t set_month   = getTwoDigitsBCD("Enter Month (tens then ones)\r\n");
    uint8_t set_year    = getTwoDigitsBCD("Enter Year (last two digits)\r\n");

    // --- Write all to RTC ---
    I2C_Write(addr, secreg, set_seconds);
    I2C_Write(addr, minreg, set_minutes);
    I2C_Write(addr, hourreg, set_hours);
    I2C_Write(addr, dayreg, set_day);
    I2C_Write(addr, monthreg, set_month);
    I2C_Write(addr, yearreg, set_year);

    USART2_Print("Time and date set!\r\n");
}
// --- Helper: convert BCD to decimal ---
uint8_t fromBCD(uint8_t val)
{
    return ((val >> 4) * 10) + (val & 0x0F);
}

// Printing data to the USART

void print_data(void) {
					
		uint8_t slave_addr = 0x68;   // Example I2C device address
		uint8_t secreg   = 0x00;
		uint8_t minreg   = 0x01;
    uint8_t hourreg  = 0x02;
    uint8_t dayreg   = 0x04;
    uint8_t monthreg = 0x05;
    uint8_t yearreg  = 0x06;
	
	
	       if (Read_Keypad() == 10)
       {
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

            // --- Print formatted time/date ---
            char buf[64];
            sprintf(buf, "%02u:%02u:%02u  %02u/%02u/20%02u\r\n", 
                    hour, min, sec,  month, day, year);
            USART2_Print(buf);
       }
        else if (Read_Keypad() == 12)
        {
            setTimeDate(); // Ask user for new time/date
        }
}
