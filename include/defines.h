#ifndef DEFINES_H
#define DEFINES_H

#define SETBIT(WORD,BITPOS)          ((WORD) |= (1U << (BITPOS)))
#define CLRBIT(WORD,BITPOS)          ((WORD) &= ~(1U << (BITPOS)))
#define CPLBIT(WORD,BITPOS)          ((WORD) ^= (1U << (BITPOS)))
#define WRITEBIT(WORD,BITPOS,BIT)    ((WORD) = (((WORD) & ~(1U << (BITPOS))) | (((BIT) & 1U) << (BITPOS))))
#define READBIT(WORD,BITPOS)         (((WORD) >> (BITPOS)) & 1U)
#define READWRITEBIT(WORD,DBIT,SBIT) ((WORD) = (((WORD) & ~(1U << (DBIT))) | ((((WORD) >> (SBIT)) & 1U) << (DBIT))))
#define READWRITEBIT2(DWORD,DBIT,SWORD,SBIT) ((DWORD) = (((DWORD) & ~(1U << (DBIT))) | ((((SWORD) >> (SBIT)) & 1U) << (DBIT))))
#define WRITENIBBLE(WORD,STARTBIT,VAL) ((WORD) = (((WORD) & ~(15U << (STARTBIT))) | (((VAL) & 15U) << (STARTBIT))))
#define READNIBBLE(WORD,STARTBIT)     (((WORD) >> (STARTBIT)) & 15U)
#define WRITEBYTE(WORD,STARTBIT,VAL)  ((WORD) = (((WORD) & ~((u32)255U << (STARTBIT))) | ((u32)(u8)(VAL) << (STARTBIT))))
#define READBYTE(WORD,STARTBIT)       (((WORD) >> (STARTBIT)) & 255U)

#endif
