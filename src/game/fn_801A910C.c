#include "game.h"

typedef struct Flags { u8 pad0[0xA9C]; u32 bits[1]; } Flags;
extern void (*lbl_8024AB1C[])(s32);

void fn_801A910C(void)
{
    s16 i;
    for (i = 0; i <= 25; i++) {
        if (((Flags *)lbl_803381B0)->bits[i >> 5] & (0x80000000 >> (i & 31))) lbl_8024AB1C[i](i);
    }
}
