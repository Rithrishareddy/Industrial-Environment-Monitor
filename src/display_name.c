#include "delay.h"
#include "display_name.h"
#include "lcd.h"
#include "lcd_defines.h"

void display_name(void)
{
    CmdLCD(GOTO_LINE1_POS0);
    StrLCD("Rithrisha");
    CmdLCD(GOTO_LINE2_POS0);
    StrLCD("TEMP Monitor");
    delay_s(1);
}
