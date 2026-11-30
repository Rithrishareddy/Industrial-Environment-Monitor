#ifndef UART_H
#define UART_H
#include "types.h"

void UART0_Init(void);
void UART0_Tx(u8 sDat);
u8 UART0_Rx(void);
void U0_TxStr(const s8 *s);
void U0_TxU32(u32 n);
void U0_TxS32(s32 n);
void U0_TxF32(f32 value, u8 nDP);
s8 *U0_RxStr(void);
void UART0_Tx2Digits(u32 value);
void Log_Temperature(u32 date, u32 month, u32 year,
                     u32 hour, u32 minute, u32 second,
                     f32 temperature);

#endif
