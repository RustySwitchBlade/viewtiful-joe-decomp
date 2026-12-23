#include "game.h"

void fn_800050EC(s32, s32, s32);

void fn_801442A0(void *arg0) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0xCE));
    switch ((s32) temp_r0) {
    case 0:
        fn_800050EC(0, 1, 1);
        (*(u8 *)((u8 *)arg0 + 0xCE)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xCE)) + 1);
        return;
    case 1:
        (*(f32 *)((u8 *)lbl_803381B0 + 0x1AF8)) = (f32) ((*(f32 *)((u8 *)lbl_803381B0 + 0x1AF8)) + 2.0f);
        return;
    }
}
