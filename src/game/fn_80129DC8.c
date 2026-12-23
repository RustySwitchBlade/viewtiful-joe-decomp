#include "game.h"

s32 fn_8012032C(void *, s32, s32);
extern u8 lbl_802D95C0[];

s32 fn_80129DC8(void *a, s32 b) {
    u8 *base = lbl_802D95C0;

    if (lbl_803381B0->flags574 & 0x08000000) {
        return 0;
    }
    *(u16 *)(base + 0x46) = 1;
    *(u16 *)(base + 0x48) = 0x400;
    return fn_8012032C(a, b, 0);
}
