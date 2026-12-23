#include "game.h"

extern u8 lbl_80263680[];

void fn_800C2770(s16 arg0, s16 arg1, s32 arg2, s8 arg3, s32 arg4) {
    u8 *base = lbl_80263680;
    (*(u16 *)(base + 0x1000)) = arg0;
    (*(u16 *)(base + 0x1002)) = arg1;
    (*(u8 *)(base + 0x100D)) = arg3;
    (*(s32 *)(base + 0x1008)) = arg4;
    (*(s32 *)(base + 0x1004)) = arg2;
}
