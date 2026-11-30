//kpm.c
#include <LPC21xx.h>
#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"
/*
u8 kpmLUT[4][4]=
{
        {0,1,2,3},
        {4,5,6,7},
        {8,9,10,11},
        {12,13,14,15}
};
*/
u8 kpmLUT[4][4]=
{
        {'7','8','9','A'},
        {'4','5','6','B'},
        {'1','2','3','C'},
        {'*','0','#','D'}
};
void InitKPM(void)
{
  //ground all row lines
  WRITENIBBLE(IODIR1,ROW0,15);
        //all col lines are input high
        //default any input & high
}

u32 ColScan(void)
{
        u32 t;
        t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;
        return t;
}

u32 RowCheck(void)
{
        u32 r;
        for(r=0;r<4;r++)
        {
                //ground iteratively one row
                //at a time,keeping other rows high
                WRITENIBBLE(IOPIN1,ROW0,~(1<<r));
                //check if key was pressed in that row
                if(!ColScan())
                        break;
        }
  //re-initialize all rows as ground
  WRITENIBBLE(IOPIN1,ROW0,0);
  return r;
}

u32 ColCheck(void)
{
        u32 c;
        for(c=0;c<4;c++)
        {
                if(READBIT(IOPIN1,COL0+c)==0)
                        break;
        }
        return c;
}

u8 KeyScan(void)
{
         u8 keyV;
		 u32 r,c;
   //wait for any key press
   while(ColScan());
   //if any key pressed,
   //identify row in which key was pressed
   r=RowCheck();
   //identify col in which key was pressed
   c=ColCheck();
   //extract key value from LUT
   delay_ms(100);
   //while(!ColScan());
   keyV=kpmLUT[r][c];

   return keyV;
}
u32 Readnum(void)
{
        u32 keyV,sum=0;
        while(1)
        {
                keyV=KeyScan();
                //delay_ms(100);
                while(ColScan()==0);
                if((keyV>='0') && (keyV<='9'))
                {
                        sum=(sum*10)+(keyV-'0');
                        CmdLCD(GOTO_LINE2_POS0);
                        U32LCD(sum);
                        }
                else if(keyV=='*')
                {
                                CmdLCD(0x10);
                                CharLCD(' ');
                                CmdLCD(0x10);
                                sum/=10;
                }
                else if(keyV=='#')
                        break;
                }
        return sum;
}

/*int val;

int main()
{
	InitLCD();
	InitKPM();
	while(1)
	{
		val= KeyScan();
		while(ColScan()==0);
		CmdLCD(0xc0);
		CharLCD(val);
	}
} */

