#include "game.h"

s32 OSGetSoundMode(void *);
void fn_8012278C(s32);
extern u8 lbl_802D95C0[];

void fn_801226DC(void *arg0) {
    u8 *base = lbl_802D95C0;
    s32 temp_r3;

    temp_r3 = OSGetSoundMode(arg0);
    if (temp_r3 == 0) {
        (*(s32 *)(base + 0x4)) = temp_r3;
    } else {
        (*(s32 *)(base + 0x4)) = 1;
    }
    fn_8012278C(base);
}
