#include "game.h"

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);

s32 fn_8012C584(void) {
    void *held;
    fn_800050EC(0, 0, 1);
    fn_80004FF8(5985.0f, 250.0f, 11985.0f, -0.27f, 0.0f, 400.0f);
    lbl_803381B0->flagsA78 |= 0x08000000;
    held = lbl_803381B0;
    (*(f32 *)((u8 *)held + 0x1BFC)) = (f32) 2.0f;
    (*(f32 *)((u8 *)held + 0x1C00)) = (f32) 2.0f;
    __asm__ volatile("" ::: "memory");
}
