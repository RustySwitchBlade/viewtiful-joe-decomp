#include "game.h"

extern u8 lbl_802D95C0[];

void fn_80125EE4(s32 arg0, s32 arg1) {
    u8 *base = lbl_802D95C0;
    s16 temp_r4;

    temp_r4 = arg1 << 8;
    if (arg0 & 1) {
        (*(u16 *)(base + 0x2E)) = temp_r4;
    }
    if (arg0 & 2) {
        (*(u16 *)(base + 0x30)) = temp_r4;
    }
    if (arg0 & 4) {
        (*(u16 *)(base + 0x32)) = temp_r4;
    }
    if (arg0 & 8) {
        (*(u16 *)(base + 0x34)) = temp_r4;
    }
    if (arg0 & 0x10) {
        (*(u16 *)(base + 0x36)) = temp_r4;
    }
    if (arg0 & 0x20) {
        (*(u16 *)(base + 0x38)) = temp_r4;
    }
}
