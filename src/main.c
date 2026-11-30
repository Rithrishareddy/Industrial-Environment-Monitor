#include <LPC21xx.h>
#include "types.h"
#include "delay.h"
#include "adc.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "rtc.h"
#include "kpm.h"
#include "uart.h"
#include "lm35.h"
#include "intrepputs.h"
#include "display_name.h"

int main(void)
{
   // CharLCD('V');
    f32 temperature;
    s32 hour, minute, second;
    s32 date, month, year;

    s32 last_logged_minute = -1;
    s32 last_logged_date = -1;
    s32 last_logged_month = -1;
    s32 last_logged_year = -1;

    // Initialize all peripherals. 
	/*IODIR0=0XFFFFFFFF;
	while(1)
	{
		IOSET0=0XFFFFFFFF;
		delay_ms(100);
		IOCLR0=0XFFFFFFFF;
		delay_ms(100);
	}  */
    InitLCD();
    // CharLCD('v');
	Init_ADC();
    RTC_Init();
    InitKPM();
    UART0_Init();

     //P0.3 is then configured as EINT1; 
    eint1_enable();
     //CharLCD('v');
	 delay_ms(300);
    display_name();
    CmdLCD(CLEAR_LCD);

    U0_TxStr("\r\nIndustrial Environmental Monitoring System\r\n");
    //U0_TxStr("Date       Time       Temperature\r\n");

    while (1)
    {
        /* Enter the RTC menu after the EINT0 push-button interrupt. */
        if (edit_mode != 0)
        {
            edit_menu();
            if (edit_mode == 0)
                last_logged_minute = -1;
        }

        temperature = READ_LM35();
        GET_RTC_Time_Info(&hour, &minute, &second);
        GET_RTC_Date_Info(&date, &month, &year);

        
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("                ");
        CmdLCD(GOTO_LINE1_POS0);
        StrLCD("T:");
        F32LCD(temperature, 1U);
        CharLCD(0xDF);
        CharLCD('C');

        CmdLCD(GOTO_LINE2_POS0);
        StrLCD("                ");
        CmdLCD(GOTO_LINE2_POS0);
        /* Alternate time and date because the LCD has only 16 columns. */
        if ((second % 2) == 0)
        {
            CharLCD((u8)(hour / 10 + '0'));
            CharLCD((u8)(hour % 10 + '0'));
            CharLCD(':');
            CharLCD((u8)(minute / 10 + '0'));
            CharLCD((u8)(minute % 10 + '0'));
            CharLCD(':');
            CharLCD((u8)(second / 10 + '0'));
            CharLCD((u8)(second % 10 + '0'));
        }
        else
        {
            CharLCD((u8)(date / 10 + '0'));
            CharLCD((u8)(date % 10 + '0'));
            CharLCD('/');
            CharLCD((u8)(month / 10 + '0'));
            CharLCD((u8)(month % 10 + '0'));
            CharLCD('/');
            U32LCD((u32)year);
        }

        LED_Buzzer_check(temperature);

        /* Send one record at second zero, once for each minute/date. */
        if ((second == 0) &&
            ((minute != last_logged_minute) ||
             (date != last_logged_date) ||
             (month != last_logged_month) ||
             (year != last_logged_year)))
        {
            Log_Temperature((u32)date, (u32)month, (u32)year,
                            (u32)hour, (u32)minute, (u32)second,
                            temperature);

            last_logged_minute = minute;
            last_logged_date = date;
            last_logged_month = month;
            last_logged_year = year;
        }

        delay_ms(200);
    }
}
