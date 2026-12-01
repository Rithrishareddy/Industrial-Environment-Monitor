##include <LPC21xx.h>
#include "types.h"
#include "uart.h"
#include "uart_defines.h"

// Initialize UART0
void UART0_Init(void)
{
    // Configure P0.0 and P0.1 as TXD0 and RXD0
    // P0.1 is later used for EINT0
    PINSEL0 &= ~((3 << 2) | (3 << 0));
    PINSEL0 |= TXD0_PIN_FUNC | RXD0_PIN_FUNC;

    // Enable DLAB and select 8-bit data
    U0LCR = (1 << DLAB_BIT) | (_8BIT << WORD_LEN_SEL_BITS);

    // Load divisor value to set baud rate
    U0DLL = (u8)(DIVISOR & 0xFFU);
    U0DLM = (u8)((DIVISOR >> 8) & 0xFFU);

    // Clear DLAB to access UART data registers
    U0LCR &= ~(1U << DLAB_BIT);
}

// Transmit a single character
void UART0_Tx(u8 sDat)
{
    // Wait until transmitter is empty
    while (((U0LSR >> TEMT_BIT) & 1) == 0) { }

    U0THR = sDat;

    // Wait until transmission is completed
    while (((U0LSR >> TEMT_BIT) & 1) == 0) { }
}

// Receive a single character
u8 UART0_Rx(void)
{
    // Wait until data is received
    while (((U0LSR >> DR_BIT) & 1) == 0) { }

    return (u8)U0RBR;
}

// Transmit a string
void U0_TxStr(const s8 *s)
{
    while (*s)
        UART0_Tx((u8)*s++);
}

// Transmit an unsigned integer
void U0_TxU32(u32 n)
{
    u8 digits[10];
    s32 i = 0;

    // Handle zero separately
    if (n == 0U)
    {
        UART0_Tx('0');
        return;
    }

    // Extract digits and convert them into ASCII
    while ((n > 0U) && (i < 10))
    {
        digits[i++] = (u8)((n % 10U) + '0');
        n /= 10U;
    }

    // Transmit digits in reverse order
    while (i > 0)
        UART0_Tx(digits[--i]);
}

// Transmit a signed integer
void U0_TxS32(s32 n)
{
    if (n < 0)
    {
        // Print minus sign for negative numbers
        UART0_Tx('-');

        // Convert to magnitude without signed overflow
        U0_TxU32((u32)(-(n + 1)) + 1U);
    }
    else
        U0_TxU32((u32)n);
}

// Transmit a floating point number
void U0_TxF32(f32 value, u8 nDP)
{
    u32 scale = 1U;
    u32 scaled;
    u32 whole;
    u32 fraction;
    u8 i;

    // Limit decimal places to 6
    if (nDP > 6U)
        nDP = 6U;

    // Calculate scaling factor
    for (i = 0U; i < nDP; i++)
        scale *= 10U;

    // Handle negative values
    if (value < 0.0f)
    {
        UART0_Tx('-');
        value = -value;
    }

    // Scale and round the floating point value
    scaled = (u32)(value * (f32)scale + 0.5f);

    // Separate integer and fractional parts
    whole = scaled / scale;
    fraction = scaled % scale;

    U0_TxU32(whole);

    // Transmit digits after the decimal point
    if (nDP > 0U)
    {
        UART0_Tx('.');
        scale /= 10U;

        while (scale > 0U)
        {
            UART0_Tx((u8)('0' + ((fraction / scale) % 10U)));
            scale /= 10U;
        }
    }
}

// Transmit a value in two-digit format
void UART0_Tx2Digits(u32 value)
{
    value %= 100U;

    UART0_Tx((u8)((value / 10U) + '0'));
    UART0_Tx((u8)((value % 10U) + '0'));
}

// Send date, time and temperature to the serial terminal
void Log_Temperature(u32 date, u32 month, u32 year,
                     u32 hour, u32 minute, u32 second,
                     f32 temperature)
{
    // Transmit date in DD/MM/YYYY format
    U0_TxStr("Date: ");
    UART0_Tx2Digits(date);
    UART0_Tx('/');
    UART0_Tx2Digits(month);
    UART0_Tx('/');
    U0_TxU32(year);

    // Transmit time in HH:MM:SS format
    U0_TxStr(" Time: ");
    UART0_Tx2Digits(hour);
    UART0_Tx(':');
    UART0_Tx2Digits(minute);
    UART0_Tx(':');
    UART0_Tx2Digits(second);

    // Transmit temperature with one decimal place
    U0_TxStr(" Temperature: ");
    U0_TxF32(temperature, 1U);
    U0_TxStr(" C\r\n");
}

// Receive a string through UART
s8 *U0_RxStr(void)
{
    static s8 rBuff[100];
    u32 i = 0U;
    s8 ch;

    while (1)
    {
        ch = (s8)UART0_Rx();

        // Stop receiving when Enter is pressed
        if ((ch == '\n') || (ch == '\r'))
            break;

        // Store characters within the buffer limit
        if (i < (sizeof(rBuff) - 1U))
        {
            rBuff[i++] = ch;

            // Echo the received character
            UART0_Tx((u8)ch);
        }
    }

    // Terminate the received string
    rBuff[i] = '\0';

    U0_TxStr("\r\n");

    return rBuff;
}
