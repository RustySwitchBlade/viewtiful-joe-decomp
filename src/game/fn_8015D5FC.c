#include "game.h"

s32 fn_8009F844(s32);
void fn_8018D1FC(s32, s32, void *, void *, s32);
extern u8 lbl_80244094[];
extern u8 lbl_8024409C[];

void fn_8015D5FC(s32 arg0) {
    if ((fn_8009F844(0x51) == 0) && ((*(s32 *)((u8 *)lbl_803381B0 + 0x128)) & 0x10000000)) {
        fn_8018D1FC(arg0, 1, lbl_8024409C, lbl_80244094, 0);
    }
}
