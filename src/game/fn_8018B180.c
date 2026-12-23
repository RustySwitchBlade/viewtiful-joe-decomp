#include "game.h"

typedef struct Flags { u8 pad0[0xAF0]; u32 bits[1]; } Flags;

void fn_8018B180(s32 mask, s32 set)
{
    s8 i;
    s32 bit;
    if (mask == 0xFF) return;
    for (i = 0; i <= 31; i++) {
        bit = 1 << i;
        if (mask & bit) {
            if (set) ((Flags *)lbl_803381B0)->bits[i >> 5] |= 0x80000000 >> (i & 31);
            else ((Flags *)lbl_803381B0)->bits[i >> 5] &= ~(0x80000000 >> (i & 31));
        }
    }
}
