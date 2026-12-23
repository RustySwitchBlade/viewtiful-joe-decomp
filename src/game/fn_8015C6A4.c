#include "game.h"

f64 fn_801B5398(f32);
extern f64 lbl_80209D20[];
extern f64 lbl_80209D28[];

void fn_8015C6A4(void *arg0) {
    register Game *var_r30 asm("r30");
    register f32 temp_f0 asm("fr0");
    f32 temp_f0_2;
    register f64 var_f0 asm("fr0");
    register f64 var_f1 asm("fr1");
    register u32 temp_r0 asm("r0");
    register u8 temp_r9 asm("r9");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x90));
    switch ((s32) temp_r9) {
    case 0:
        { register u8 next asm("r0"); next = temp_r9 + 1; (*(u8 *)((u8 *)arg0 + 0x90)) = next; }
        return;
    case 1:
        if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
            temp_r0 = lbl_803381B0->flagsA90;
            if (!(temp_r0 & 0x08000000)) {
                if (temp_r0 & 0x10000000) {
                    temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + 0.01f;
                    (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
                    if (temp_f0 > 6.2831855f) {
                        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) (temp_f0 - 6.2831855f);
                    }
                    var_r30 = lbl_803381B0;
                    var_f1 = fn_801B5398((*(f32 *)((u8 *)arg0 + 0xA4)));
                    var_f0 = lbl_80209D20[0];
                } else {
                    temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0xA4)) + 0.01f;
                    (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0_2;
                    if (temp_f0_2 > 6.2831855f) {
                        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) (temp_f0_2 - 6.2831855f);
                    }
                    var_r30 = lbl_803381B0;
                    var_f1 = fn_801B5398((*(f32 *)((u8 *)arg0 + 0xA4)));
                    var_f0 = lbl_80209D28[0];
                }
                var_f1 = var_f1 / var_f0;
                (*(f32 *)((u8 *)var_r30 + 0x1B20)) = (f32) var_f1;
            }
        }
        return;
    }
}
