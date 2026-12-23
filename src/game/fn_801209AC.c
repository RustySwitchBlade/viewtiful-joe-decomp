#include "game.h"

extern u8 lbl_802D95C0[];

s32 fn_801209AC(u16 arg0, s16 arg1) {
    u8 *base = lbl_802D95C0;
    if ((*(u16 *)(base + 0x20)) & 0x10) {
        return 1;
    }
    if (arg0 == 0x200) {
        (*(u16 *)(base + 0x2A)) = arg1;
    }
    (*(u16 *)(base + 0x24)) = (u16) (arg0 | (*(u16 *)(base + 0x24)));
    return 0;
}
