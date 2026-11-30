#ifndef LM35_H
#define LM35_H
#include "types.h"
f32 READ_LM35(void);
void disp_temp(f32 tempc);
void LED_ON(void);
void LED_OFF(void);
void Buzzer_ON(void);
void Buzzer_OFF(void);
void LED_Buzzer_check(f32 tempc);
#endif
