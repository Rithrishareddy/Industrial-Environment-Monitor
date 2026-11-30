#include <LPC21xx.h>
#include "types.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "rtc.h"

void RTC_Init(void)
{
    PREINT = PREINT_VAL;
    PREFRAC = PREFRAC_VAL;
    CCR = RTC_ENABLE;
}

void SET_RTC_Time_Info(u32 hour, u32 minute, u32 second)
{
    HOUR = hour;
    MIN = minute;
    SEC = second;
}

void GET_RTC_Time_Info(s32 *hour, s32 *minute, s32 *second)
{
    *hour = (s32)HOUR;
    *minute = (s32)MIN;
    *second = (s32)SEC;
}

void Display_RTC_Time(u32 hour, u32 minute, u32 second)
{
    CmdLCD(GOTO_LINE1_POS0);
    CharLCD((u8)(hour / 10U + '0'));
    CharLCD((u8)(hour % 10U + '0'));
    CharLCD(':');
    CharLCD((u8)(minute / 10U + '0'));
    CharLCD((u8)(minute % 10U + '0'));
    CharLCD(':');
    CharLCD((u8)(second / 10U + '0'));
    CharLCD((u8)(second % 10U + '0'));
}

void SET_RTC_Date_Info(u32 date, u32 month, u32 year)
{
    DOM = date;
    MONTH = month;
    YEAR = year;
}

void GET_RTC_Date_Info(s32 *date, s32 *month, s32 *year)
{
    *date = (s32)DOM;
    *month = (s32)MONTH;
    *year = (s32)YEAR;
}

void Display_RTC_Date(u32 date, u32 month, u32 year)
{
    CmdLCD(GOTO_LINE2_POS0);
    CharLCD((u8)(date / 10U + '0'));
    CharLCD((u8)(date % 10U + '0'));
    CharLCD('/');
    CharLCD((u8)(month / 10U + '0'));
    CharLCD((u8)(month % 10U + '0'));
    CharLCD('/');
    U32LCD(year);
}
