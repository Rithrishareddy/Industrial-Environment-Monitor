#include <LPC21xx.h>
#include "types.h"
#include "uart.h"
#include "uart_defines.h"

void UART0_Init(void)
{
    /* P0.0 = TXD0, P0.1 initially selected as RXD0.
       EINT0 setup later takes over P0.1; UART transmit remains available. */
    PINSEL0 &= ~((3 << 2) | (3<< 0));
    PINSEL0 |= TXD0_PIN_FUNC | RXD0_PIN_FUNC;

    U0LCR = (1 << DLAB_BIT) | (_8BIT << WORD_LEN_SEL_BITS);
    U0DLL = (u8)(DIVISOR & 0xFFU);
    U0DLM = (u8)((DIVISOR >> 8) & 0xFFU);
    U0LCR &= ~(1U << DLAB_BIT);
}

void UART0_Tx(u8 sDat)
{
    while (((U0LSR >> TEMT_BIT) & 1) == 0) { }
    U0THR = sDat;
    while (((U0LSR >> TEMT_BIT) & 1) == 0) { }
}

u8 UART0_Rx(void)
{
    while (((U0LSR >> DR_BIT) & 1) == 0) { }
    return (u8)U0RBR;
}

void U0_TxStr(const s8 *s)
{
    while (*s)
        UART0_Tx((u8)*s++);
}

void U0_TxU32(u32 n)
{
    u8 digits[10];
    s32 i = 0;

    if (n == 0U)
    {
        UART0_Tx('0');
        return;
    }

    while ((n > 0U) && (i < 10))
    {
        digits[i++] = (u8)((n % 10U) + '0');
        n /= 10U;
    }
    while (i > 0)
        UART0_Tx(digits[--i]);
}

void U0_TxS32(s32 n)
{
    if (n < 0)
    {
        UART0_Tx('-');
        U0_TxU32((u32)(-(n + 1)) + 1U);
    }
    else
        U0_TxU32((u32)n);
}

void U0_TxF32(f32 value, u8 nDP)
{
    u32 scale = 1U;
    u32 scaled;
    u32 whole;
    u32 fraction;
    u8 i;

    if (nDP > 6U)
        nDP = 6U;
    for (i = 0U; i < nDP; i++)
        scale *= 10U;

    if (value < 0.0f)
    {
        UART0_Tx('-');
        value = -value;
    }

    scaled = (u32)(value * (f32)scale + 0.5f);
    whole = scaled / scale;
    fraction = scaled % scale;
    U0_TxU32(whole);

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

void UART0_Tx2Digits(u32 value)
{
    value %= 100U;
    UART0_Tx((u8)((value / 10U) + '0'));
    UART0_Tx((u8)((value % 10U) + '0'));
}

void Log_Temperature(u32 date, u32 month, u32 year,
                     u32 hour, u32 minute, u32 second,
                     f32 temperature)
{
    U0_TxStr("Date: ");
    UART0_Tx2Digits(date);
    UART0_Tx('/');
    UART0_Tx2Digits(month);
    UART0_Tx('/');
    U0_TxU32(year);

    U0_TxStr(" Time: ");
    UART0_Tx2Digits(hour);
    UART0_Tx(':');
    UART0_Tx2Digits(minute);
    UART0_Tx(':');
    UART0_Tx2Digits(second);

    U0_TxStr(" Temperature: ");
    U0_TxF32(temperature, 1U);
    U0_TxStr(" C\r\n");
}

s8 *U0_RxStr(void)
{
    static s8 rBuff[100];
    u32 i = 0U;
    s8 ch;

    while (1)
    {
        ch = (s8)UART0_Rx();
        if ((ch == '\n') || (ch == '\r'))
            break;
        if (i < (sizeof(rBuff) - 1U))
        {
            rBuff[i++] = ch;
            UART0_Tx((u8)ch);
        }
    }
    rBuff[i] = '\0';
    U0_TxStr("\r\n");
    return rBuff;
}
