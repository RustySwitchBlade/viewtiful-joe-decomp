#include "game.h"

void fn_80005378(s32, s32, f32);
f64 fn_801B5398(f32);
extern f64 lbl_80209D40[];

void fn_8015C7A4(void *arg0) {
    Game *temp_r30;
    f32 temp_f0;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x90));
    switch ((s32) temp_r0) {
    case 0:
        fn_80005378(1, -1, 2.0f);
        (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
        return;
    case 1:
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + 0.01f;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
        if (temp_f0 > 6.2831855f) {
            (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) (temp_f0 - 6.2831855f);
        }
        temp_r30 = lbl_803381B0;
        (*(f32 *)((u8 *)temp_r30 + 0x1B20)) = (f32) (fn_801B5398((*(f32 *)((u8 *)arg0 + 0xA4))) / lbl_80209D40[0]);
        return;
    }
}
