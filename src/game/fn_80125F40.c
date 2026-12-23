#include "game.h"

extern u8 lbl_802D95C0[];

s32 fn_80125F40(s32 arg0) {
    u8 *base = lbl_802D95C0;
    s16 var_r0;

    var_r0 = 0;
    if (arg0 == 1) {
        var_r0 = (*(s16 *)(base + 0x2E));
    }
    if (arg0 == 2) {
        var_r0 = (*(s16 *)(base + 0x30));
    }
    if (arg0 == 4) {
        var_r0 = (*(s16 *)(base + 0x32));
    }
    if (arg0 == 8) {
        var_r0 = (*(s16 *)(base + 0x34));
    }
    if (arg0 == 0x10) {
        var_r0 = (*(s16 *)(base + 0x36));
    }
    if (arg0 == 0x20) {
        var_r0 = (*(s16 *)(base + 0x38));
    }
    return var_r0 >> 8;
}
