#ifndef RTC_H
#define RTC_H
#include "types.h"

void RTC_Init(void);
void SET_RTC_Time_Info(u32 hour, u32 minute, u32 second);
void GET_RTC_Time_Info(s32 *hour, s32 *minute, s32 *second);
void Display_RTC_Time(u32 hour, u32 minute, u32 second);
void SET_RTC_Date_Info(u32 date, u32 month, u32 year);
void GET_RTC_Date_Info(s32 *date, s32 *month, s32 *year);
void Display_RTC_Date(u32 date, u32 month, u32 year);

#define FOSC 12000000
#define CCLK (5*FOSC)
#define PCLK (CCLK/4)
#define PREINT_VAL  ((int)((PCLK / 32768) - 1))
#define PREFRAC_VAL ((int)(PCLK - ((PREINT_VAL + 1) * 32768)))
#define RTC_ENABLE (1U << 0)
#define RTC_RESET  (1U << 1)
#define RTC_CLKSRC (1U << 4)

#endif
