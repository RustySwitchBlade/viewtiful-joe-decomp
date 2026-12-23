#include "game.h"

void fn_800A0DB0(s32, s32, s32, f32);

void fn_800A1198(void *arg0) {
    s32 var_r9;

    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        var_r9 = (*(s32 *)((u8 *)arg0 + 0x82C)) & 2;
        if (var_r9 != 0) {
            var_r9 = (*(u16 *)((u8 *)arg0 + 0x832));
            (*(u16 *)((u8 *)arg0 + 0x832)) = (u16) (var_r9 * 3);
        }
        fn_800A0DB0(arg0 + 0x60, (*(u16 *)((u8 *)arg0 + 0x832)), 0, (*(f32 *)((u8 *)arg0 + 0x70)));
    }
}
