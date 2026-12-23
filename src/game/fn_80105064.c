#include "game.h"

void fn_800FE8C0(void *, s32, s32);

s32 fn_80105064(void *arg0) {
    s32 var_r3;

    if (!((*(s32 *)((u8 *)lbl_803381B0 + 0xF4)) & 0x80) || ((*(s32 *)((u8 *)arg0 + 0x7E8)) & 0x800) || ((s32) (*(u8 *)((u8 *)arg0 + 0x10E4)) == 0)) {
        return 0;
    }
    if (((s32) ((*(s32 *)((u8 *)arg0 + 0x90)) & 0xFFFF0000) != 0x01100000) || (var_r3 = 0, (((s32) (*(u8 *)((u8 *)arg0 + 0x92)) == 3) != 0))) {
        fn_800FE8C0(arg0, 1, 0x10);
        if ((*(s32 *)((u8 *)arg0 + 0x7E8)) & 0x200) {
            (*(u8 *)((u8 *)arg0 + 0x93)) = 1;
        }
        var_r3 = 1;
    }
    return var_r3;
}
