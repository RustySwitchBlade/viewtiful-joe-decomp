#include "game.h"

void fn_800FE8C0(s32, s32, s32);
s32 fn_8019D630(void);
f32 sinf(f32);

void fn_800B927C(void *arg0) {
    f32 read_2;
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 temp_f1;
    register f32 temp_f31 asm("fr31");
    f32 var_f0;
    f32 var_f13;

    temp_f31 = lbl_803381B0->value52484;
    var_f0 = (temp_f31 * 0.05f) + (*(f32 *)((u8 *)arg0 + 0x7B0));
    (*(f32 *)((u8 *)arg0 + 0x7B0)) = var_f0;
    if ((var_f0 >= 3.1415927f)) {
        do {
            var_f0 -= 6.2831855f;
        } while ((var_f0 >= 3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x7B0)) = var_f0;
    }
    __asm__ volatile("" ::: "memory");
    __asm__ volatile("" ::: "memory");
    var_f13 = (*(f32 *)((u8 *)arg0 + 0x7B0));
    if ((var_f13 <= -3.1415927f)) {
        do {
            temp_f0 = var_f13 + 6.2831855f;
            var_f13 = temp_f0;
        } while ((temp_f0 <= -3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x7B0)) = temp_f0;
    }
    temp_f1 = (sinf((*(f32 *)((u8 *)arg0 + 0x7B0))) * 1.1f * temp_f31) + (*(f32 *)((u8 *)arg0 + 0x64));
    read_2 = (*(f32 *)((u8 *)arg0 + 0x7C4));
    (*(f32 *)((u8 *)arg0 + 0x7C4)) = read_2 + temp_f31;
    (*(f32 *)((u8 *)arg0 + 0x64)) = temp_f1;
    if ((read_2 + temp_f31 >= 96.0f)) {
        (*(f32 *)((u8 *)arg0 + 0x7C4)) = (f32) 0.0f;
        if (((*(f32 *)((u8 *)arg0 + 0x68)) < player->transform.position.z) || (fn_8019D630() & 1)) {
            fn_800FE8C0(arg0, 1, 2);
            return;
        }
        fn_800FE8C0(arg0, 1, 3);
    }
}
