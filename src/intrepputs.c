#include <LPC21xx.h>
#include "types.h"
#include "kpm.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "rtc.h"
#include "delay.h"
#include "pin_defines.h"
#include "intrepputs.h"

volatile u32 edit_mode = 0U;

void eint1_isr(void) __irq
{
    if (((IOPIN0 >> EINT1_SW1) & 1) == 0)
        edit_mode = 1;

    EXTINT = (1 << 1);       /* clear EINT0 interrupt flag */
    VICVectAddr = 0;         /* end of interrupt */
}

void eint1_enable(void)
{
    /* P0.3 function 10 selects EINT0 (not function 11). */
    PINSEL0 &= ~(3U << 6);
    PINSEL0 |=  (3U << 6);

    EXTPOLAR &= ~(1 << 1);   /* falling edge */
    EXTINT = (1 << 1);        /* clear pending flag */
    VICIntSelect &= ~(1 << EINT1_CHNO); /* select IRQ */
    VICIntEnable |= (1 << EINT1_CHNO);
    VICVectAddr0 = (u32)eint1_isr;
    VICVectCntl0 = (1 << 5) | EINT1_CHNO;
    EXTMODE |= (1 << 0);      /* edge-sensitive EINT0 */
}

void edit_menu(void)
{
    u32 choice;

    CmdLCD(CLEAR_LCD);
    StrLCD("1:EDIT RTC INFO");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("2:DATE 3:EXIT");
    delay_s(2);

    CmdLCD(CLEAR_LCD);
    StrLCD("CHOICE=");
    choice = Readnum();
	U32LCD(choice);
	//while(ColScan()==0);

    switch (choice)
    {
        case 1:
            edit_Time_menu();
            break;
        case 2:
            edit_Date_menu();
            break;
        case 3:
            CmdLCD(CLEAR_LCD);
            StrLCD("Exiting menu");
            delay_ms(800);
            edit_mode = 0;
            break;
        default:
            invalid_input();
            break;
    }
}

void edit_Time_menu(void)
{
    s32 temp_hr, temp_min, temp_sec;
    u32 input;

    GET_RTC_Time_Info(&temp_hr, &temp_min, &temp_sec);

    while (1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("Enter hour 0-23");
        input = Readnum();
        if ((input != 0xFFFFFFFFU) && (input < 24))
        {
            temp_hr = (s32)input;
            break;
        }
        invalid_input();
    }

    while (1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("Enter min 0-59");
        input = Readnum();
        if ((input != 0xFFFFFFFFU) && (input < 60))
        {
            temp_min = (s32)input;
            break;
        }
        invalid_input();
    }

    while (1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("Enter sec 0-59");
        input = Readnum();
        if ((input != 0xFFFFFFFFU) && (input < 60))
        {
            temp_sec = (s32)input;
            break;
        }
        invalid_input();
    }

    SET_RTC_Time_Info((u32)temp_hr, (u32)temp_min, (u32)temp_sec);
    CmdLCD(CLEAR_LCD);
    StrLCD("Time updated");
    delay_ms(800);
}

void edit_Date_menu(void)
{
    s32 temp_day, temp_mon, temp_yr;
    u32 input;

    GET_RTC_Date_Info(&temp_day, &temp_mon, &temp_yr);

    while (1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("Enter day 1-31");
        input = Readnum();
        if ((input != 0xFFFFFFFFU) && (input >= 1) && (input <= 31))
        {
            temp_day = (s32)input;
            break;
        }
        invalid_input();
    }

    while (1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("Enter month 1-12");
        input = Readnum();
        if ((input != 0xFFFFFFFF) && (input >= 1) && (input <= 12))
        {
            temp_mon = (s32)input;
            break;
        }
        invalid_input();
    }

    while (1)
    {
        CmdLCD(CLEAR_LCD);
        StrLCD("Enter year 2001+");
        input = Readnum();
        if ((input != 0xFFFFFFFF) && (input >= 2001) && (input <= 2099))
        {
            temp_yr = (s32)input;
            break;
        }
        invalid_input();
    }

    SET_RTC_Date_Info((u32)temp_day, (u32)temp_mon, (u32)temp_yr);
    CmdLCD(CLEAR_LCD);
    StrLCD("Date updated");
    delay_ms(800);
}

void invalid_input(void)
{
    CmdLCD(CLEAR_LCD);
    StrLCD("Invalid input");
    delay_ms(700);
}
