#include "game.h"

f32 cosf(f32);
void fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_800E36CC(s32);
f32 fn_800E9358(s32, s32, f32, f32);
void fn_800FE8C0(s32, s32, s32);
void fn_80129E1C(s32, s32, s32);

void fn_8005428C(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    register f32 temp_f0 asm("fr0");
    f32 temp_f0_2;
    register f32 temp_f11 asm("fr11");
    f32 temp_f31;
    register f32 var_f0 asm("fr0");
    register f32 var_f13 asm("fr13");
    register u8 temp_r0 asm("r0");

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        fn_800E348C(arg0, 1, (*(u16 *)((u8 *)arg0 + 0x98)), 0x11, 6);
        temp_f11 = (f64) (0x19 - ((*(u16 *)((u8 *)arg0 + 0x98)) & 7));
        (*(u8 *)((u8 *)arg0 + 0x830)) = 0xFF;
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f11;
        (*(f32 *)((u8 *)arg0 + 0x7AC)) = (*(f32 *)(((u8 *)player) + 0x28CC));
        (*(f32 *)((u8 *)arg0 + 0x7B0)) = player->value28D0;
        (*(f32 *)((u8 *)arg0 + 0x7B4)) = (*(f32 *)(((u8 *)player) + 0x28D4));
        (*(f32 *)((u8 *)arg0 + 0x7BC)) = ((player->value28D0 - (*(f32 *)((u8 *)arg0 + 0x64))) / temp_f11);
        (*(f32 *)((u8 *)arg0 + 0x7C0)) = (((*(f32 *)(((u8 *)player) + 0x28D4)) - (*(f32 *)((u8 *)arg0 + 0x68))) / temp_f11);
        (*(f32 *)((u8 *)arg0 + 0x7B8)) = (((*(f32 *)(((u8 *)player) + 0x28CC)) - (*(f32 *)((u8 *)arg0 + 0x60))) / temp_f11);
        (*(f32 *)((u8 *)arg0 + 0x7C8)) = (((*(u16 *)((u8 *)arg0 + 0x98)) * 3) + 1.5707964f);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        var_f0 = (*(f32 *)((u8 *)arg0 + 0x70)) + fn_800E9358(arg0 + 0x60, arg0 + 0x7AC, (*(f32 *)((u8 *)arg0 + 0x70)), temp_f31 * 0.13962634f);
        (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
        if ((var_f0 >= 3.1415927f)) {
            do {
                var_f0 -= 6.2831855f;
            } while ((var_f0 >= 3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
        }
        var_f13 = (*(f32 *)((u8 *)arg0 + 0x70));
        if ((var_f13 <= -3.1415927f)) {
            do {
                temp_f0 = var_f13 + 6.2831855f;
                var_f13 = temp_f0;
            } while ((temp_f0 <= -3.1415927f));
            (*(f32 *)((u8 *)arg0 + 0x70)) = temp_f0;
        }
        temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0xA4)) - temp_f31;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0_2;
        if ((temp_f0_2 <= 0.0f)) {
            fn_800FE8C0(arg0, 3, 1);
        } else {
            (*(f32 *)((u8 *)arg0 + 0x60)) = (((*(f32 *)((u8 *)arg0 + 0x7B8)) * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x60)));
            (*(f32 *)((u8 *)arg0 + 0x64)) = (((*(f32 *)((u8 *)arg0 + 0x7BC)) * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x64)));
            (*(f32 *)((u8 *)arg0 + 0x68)) = (((*(f32 *)((u8 *)arg0 + 0x7C0)) * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x68)));
            (*(f32 *)((u8 *)arg0 + 0x64)) = ((cosf((*(f32 *)((u8 *)arg0 + 0x7C8))) * 6.0f * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x64)));
            (*(f32 *)((u8 *)arg0 + 0x7C8)) = ((temp_f31 * 0.2f) + (*(f32 *)((u8 *)arg0 + 0x7C8)));
        }
        break;
    }
    if (fn_800E36CC(arg0) != 0) {
        fn_80129E1C(arg0, 1, 0);
    }
}
