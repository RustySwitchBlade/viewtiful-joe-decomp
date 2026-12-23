#include "game.h"

extern u8 lbl_8026E940[];

void fn_8019A968(void) {
    u8 *base = lbl_8026E940;
    (*(s32 *)(base + 0x14)) = 0;
    (*(s32 *)(base + 0x18)) = 0;
}
