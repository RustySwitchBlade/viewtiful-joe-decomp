#include "game.h"

void fn_8019C7CC(s32);

void fn_800EC154(void *arg0) {
    register f32 temp_f0 asm("fr0");
    register u8 temp_r9 asm("r9");

    temp_f0 = (lbl_803381B0->value52484 * 0.6f) + (*(f32 *)((u8 *)arg0 + 0x7C));
    (*(f32 *)((u8 *)arg0 + 0x7C)) = temp_f0;
    if ((temp_f0 >= 3.0f)) {
        (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 1.0f;
    }
    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x277)) - 8;
    (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9;
    if (temp_r9 <= 7U) {
        fn_8019C7CC(arg0);
    }
}
