#include "game.h"

void fn_8019C7CC(s32);

void fn_800F6E58(void *arg0) {
    register f32 temp_f13 asm("fr13");
    register u8 temp_r10 asm("r10");

    temp_r10 = (*(u8 *)((u8 *)arg0 + 0x277)) - 0xF;
    temp_f13 = lbl_803381B0->value52484 * 0.03f;
    (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x78)) + temp_f13);
    (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x7C)) + temp_f13);
    (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x80)) + temp_f13);
    (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r10;
    if (temp_r10 <= 0xEU) {
        fn_8019C7CC(arg0);
    }
}
