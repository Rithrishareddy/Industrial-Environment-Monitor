#include <LPC21xx.h>
#include "types.h"
#include "kpm.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "rtc.h"
#include "delay.h"
#include "pin_defines.h"
#include "intrepputs.h"

// Flag used to enter RTC edit mode
volatile u32 edit_mode = 0U;

// EINT1 interrupt service routine
void eint1_isr(void) __irq
{
    // Check whether the switch is pressed
    if (((IOPIN0 >> EINT1_SW1) & 1) == 0)
        edit_mode = 1;

    EXTINT = (1 << 1);       // Clear EINT1 interrupt flag
    VICVectAddr = 0;         // End of interrupt
}

// Configure and enable EINT1
void eint1_enable(void)
{
    // Configure P0.3 pin function
    PINSEL0 &= ~(3U << 6);
    PINSEL0 |=  (3U << 6);

    EXTPOLAR &= ~(1 << 1);   // Select falling edge polarity
    EXTINT = (1 << 1);       // Clear pending interrupt

    // Configure VIC for EINT1
    VICIntSelect &= ~(1 << EINT1_CHNO);
    VICIntEnable |= (1 << EINT1_CHNO);
    VICVectAddr0 = (u32)eint1_isr;
    VICVectCntl0 = (1 << 5) | EINT1_CHNO;

    EXTMODE |= (1 << 0);     // Enable edge mode for EINT0
}

// Display RTC editing options
void edit_menu(void)
{
    u32 choice;

    CmdLCD(CLEAR_LCD);
    StrLCD("1:EDIT RTC INFO");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("2:DATE 3:EXIT");
    delay_s(2);

    // Read the choice from keypad
    CmdLCD(CLEAR_LCD);
    StrLCD("CHOICE=");
    choice = Readnum();
    U32LCD(choice);

    // Perform operation based on user choice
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

// Function to change RTC time
void edit_Time_menu(void)
{
    s32 temp_hr, temp_min, temp_sec;
    u32 input;

    // Get current RTC time
    GET_RTC_Time_Info(&temp_hr, &temp_min, &temp_sec);

    // Read and validate hours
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

    // Read and validate minutes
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

    // Read and validate seconds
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

    // Update RTC with the entered time
    SET_RTC_Time_Info((u32)temp_hr, (u32)temp_min, (u32)temp_sec);

    CmdLCD(CLEAR_LCD);
    StrLCD("Time updated");
    delay_ms(800);
}

// Function to change RTC date
void edit_Date_menu(void)
{
    s32 temp_day, temp_mon, temp_yr;
    u32 input;

    // Get current RTC date
    GET_RTC_Date_Info(&temp_day, &temp_mon, &temp_yr);

    // Read date from keypad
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

    // Read and validate month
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

    // Read and validate year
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

    // Update RTC with the entered date
    SET_RTC_Date_Info((u32)temp_day, (u32)temp_mon, (u32)temp_yr);

    CmdLCD(CLEAR_LCD);
    StrLCD("Date updated");
    delay_ms(800);
}

// Display error message for invalid keypad input
void invalid_input(void)
{
    CmdLCD(CLEAR_LCD);
    StrLCD("Invalid input");
    delay_ms(700);
}
