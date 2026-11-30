#include <LPC21xx.h>
#include "defines.h"
#include "types.h"
#include "delay.h"
#include "kpm_defines.h"
#include "kpm.h"
#include "lcd.h"

#define READNUM_INVALID 0xFFFFFFFFU

static const u8 kpmLUT[4][4] =
{
    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}
};

u32 ColScan(void)
{
    u32 status = READNIBBLE(IOPIN1, COL0);
    return (status < 15U) ? 0U : 1U;
}

u32 RowCheck(void)
{
    u32 r;
    for (r = 0; r < 4U; r++)
    {
        WRITENIBBLE(IOPIN1, ROW0, (~(1U << r)) & 0x0FU);
        if (ColScan() == 0U)
            break;
    }
    WRITENIBBLE(IOPIN1, ROW0, 0x0FU);
    return r;
}

u32 ColCheck(void)
{
    u32 c;
    for (c = 0; c < 4U; c++)
    {
        if (READBIT(IOPIN1, COL0 + c) == 0U)
            break;
    }
    return c;
}

u32 KeyScan(void)
{
    u32 row, col;

    while (ColScan() != 0U) { }
    delay_ms(20); /* debounce */

    row = RowCheck();
    col = ColCheck();

    while (ColScan() == 0U) { } /* wait for key release */

    if ((row >= 4U) || (col >= 4U))
        return 0U;

    return kpmLUT[row][col];
}

void InitKPM(void)
{
    IODIR1 |= (15U << ROW0);       /* rows output */
    IODIR1 &= ~(15U << COL0);      /* columns input */
    WRITENIBBLE(IOPIN1, ROW0, 0x0FU);
}

u32 Readnum(void)
{
    u8 key;
    u32 sum = 0;
    u32 count = 0;
    u32 entered = 0;

    CmdLCD(0xC0);
    while (1)
    {
	   while(ColScan());
        key = KeyScan();
		while(!ColScan());
        if ((key >= '0') && (key <= '9'))
        {
            if (count < 10)
            {
                entered = 1;
                sum = (sum * 10) + (key - '0');
                count++;
                CharLCD((u8)key);
            }
        }
        else if (key == 'B')
        {
            if (count > 0)
            {
                count--;
                sum /= 10;
                CmdLCD(0x10); /* move cursor left */
                CharLCD(' ');
                CmdLCD(0x10);
                if (count == 0)
                    entered = 0;
            }
        }
        else if (key == '#')
        {
            break;
        }
    }

    return (entered == 0) ? READNUM_INVALID : sum;
}
