#ifndef LCD_H
#define LCD_H
#include "types.h"
void WriteLCD(u8 byte);
void CmdLCD(u8 cmd);
void InitLCD(void);
void CharLCD(u8 asciiVal);
void StrLCD(const s8 *s);
void U32LCD(u32 n);
void S32LCD(s32 n);
void F32LCD(f32 value, u8 nDP);
void BuildCGRAM(const u8 *p, u8 nBytes);
#endif
