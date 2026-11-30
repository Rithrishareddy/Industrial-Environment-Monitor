#include <LPC21xx.h>
#include "types.h"
#include "adc.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "lm35.h"
#include "pin_defines.h"
#include "delay.h"


f32 temp_val = 28.0f;
static u32 buzzer_muted = 0;

f32 READ_LM35(void)
{
    u16 dval;
    f32 eAR;
    Read_ADC(1, &dval, &eAR); 
    return (eAR * 100.0f);    
}

void disp_temp(f32 tempc)
{
    CmdLCD(0x88);
    F32LCD(tempc, 1);
    CharLCD(0xDF);
    CharLCD('C');
}

void LED_Buzzer_check(f32 tempc)
{
    /* P1.16 is an active-low input switch used to mute the buzzer. */
    IODIR1 &= ~(1 << SW2);

    if (tempc > temp_val)
    {
        LED_ON();
        if ((IOPIN1 & (1 << SW2)) == 0)
            buzzer_muted = 1;

        if (buzzer_muted == 0)
         {   Buzzer_ON();
			delay_ms(1000);
			}
        else
            Buzzer_OFF();
    }
    else
    {
        Buzzer_OFF();
        LED_OFF();
        buzzer_muted = 0;
    }
}
