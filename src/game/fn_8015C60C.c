#include "game.h"

f64 fn_801B5398(f32);
extern f64 lbl_80209D10[];

void fn_8015C60C(void *arg0) {
    register Game *temp_r30 asm("r30");
    register f32 temp_f0 asm("fr0");
    register u8 temp_r9 asm("r9");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x90));
    switch ((s32) temp_r9) {
    case 0:
        { register u8 next asm("r0"); next = temp_r9 + 1; (*(u8 *)((u8 *)arg0 + 0x90)) = next; }
        return;
    case 1:
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + 0.01f;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
        if (temp_f0 > 6.2831855f) {
            (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) (temp_f0 - 6.2831855f);
        }
        temp_r30 = lbl_803381B0;
        (*(f32 *)((u8 *)temp_r30 + 0x1B20)) = (f32) (fn_801B5398((*(f32 *)((u8 *)arg0 + 0xA4))) / lbl_80209D10[0]);
        return;
    }
}
