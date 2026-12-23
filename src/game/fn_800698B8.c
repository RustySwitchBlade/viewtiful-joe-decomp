#include "game.h"

void fn_800FE808(s32, f32, f32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_80338110;

void fn_800698B8(void *arg0) {
    f32 temp_f0;
    f32 var_f0;
    f32 var_f13;

    var_f0 = (*(f32 *)((u8 *)arg0 + 0x6C)) + fn_800E9408((*(f32 *)((u8 *)arg0 + 0x6C)), 0.34906587f, lbl_80338110 * 0.0069813174f);
    (*(f32 *)((u8 *)arg0 + 0x6C)) = var_f0;
    if ((var_f0 >= 3.1415927f)) {
        do {
            var_f0 -= 6.2831855f;
        } while ((var_f0 >= 3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x6C)) = var_f0;
    }
    var_f13 = (*(f32 *)((u8 *)arg0 + 0x6C));
    if ((var_f13 <= -3.1415927f)) {
        do {
            temp_f0 = var_f13 + 6.2831855f;
            var_f13 = temp_f0;
        } while ((temp_f0 <= -3.1415927f));
        (*(f32 *)((u8 *)arg0 + 0x6C)) = temp_f0;
    }
    fn_800FE808(arg0, lbl_80338110 * 10.0f, (*(f32 *)((u8 *)arg0 + 0x70)));
    if ((*(f32 *)((u8 *)arg0 + 0x60)) < 0.0f) {
        (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) 0.0f;
        fn_800FE8C0(arg0, 1, 3);
    }
}
