#include "game.h"

typedef struct Flags { u8 pad0[0xA9C]; u32 bits[1]; } Flags;
extern void (*lbl_8024ABEC[])(s32);

void GXSetProjection(void *, s32);
void GXSetZMode(s32, s32, s32);
void fn_801A829C(void);

void fn_801A9228(void)
{
    s16 i;
    for (i = 0; i <= 25; i++) {
        if (((Flags *)lbl_803381B0)->bits[i >> 5] & (0x80000000 >> (i & 31))) lbl_8024ABEC[i](i);
    }
    GXSetProjection((u8 *)lbl_803381B0 + 0x1A18, 0);
    GXSetZMode(1, 3, 1);
    fn_801A829C();
}
