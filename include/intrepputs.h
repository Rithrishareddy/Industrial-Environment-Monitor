#ifndef INTREPPUTS_H
#define INTREPPUTS_H
#include "types.h"

extern volatile u32 edit_mode;
void eint1_isr(void) __irq;
void eint1_enable(void);
void edit_menu(void);
void edit_Time_menu(void);
void edit_Date_menu(void);
void invalid_input(void);

#endif
