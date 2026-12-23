#include "game.h"

extern u8 lbl_802630A0[];

u32 fn_8000ACF8(void) {
    u8 *base = lbl_802630A0;
    return (*(volatile s32 *)(base + 0x8));
}
