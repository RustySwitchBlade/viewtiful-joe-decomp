#include "game.h"

void OSSetSoundMode(s32);
void fn_8012278C(s32);
extern u8 lbl_802D95C0[];

void fn_80122738(s32 arg0) {
    u8 *base = lbl_802D95C0;
    (*(s32 *)(base + 0x4)) = arg0;
    if (arg0 == 0) {
        OSSetSoundMode(0);
    } else {
        OSSetSoundMode(1);
    }
    fn_8012278C(base);
}
