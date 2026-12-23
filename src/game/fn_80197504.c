#include "game.h"

extern u8 lbl_8026E940[];

void fn_80197504(void) {
    u8 *base = lbl_8026E940;
    (*(s32 *)(base + 0x14)) = 0;
    (*(s32 *)(base + 0x10)) = 0;
    (*(s32 *)(base + 0x1C)) = 0;
    (*(s32 *)(base + 0x20)) = 0;
    (*(s32 *)(base + 0x18)) = 0;
}
