#include "game.h"

s32 fn_8012608C(s32);
extern f64 lbl_80205328[];

void fn_8012185C(void *arg0, void *arg1, void *arg2) {
    register u32 temp_r30_2 asm("r30");
    s16 temp_r9;
    s32 temp_r30;
    register u16 temp_r0 asm("r0");
    void *temp_r7;

    temp_r7 = (*(s32 *)((u8 *)arg0 + 0x2C));
    (*(f32 *)((u8 *)arg0 + 0x3C)) = (f32) (f64) (*(u16 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x34)) + 0x2));
    temp_r9 = (*(u16 *)((u8 *)temp_r7 + 0x2));
    temp_r30 = (((*(u8 *)((u8 *)arg2 + 0x1)) - (*(u8 *)((u8 *)temp_r7 + 0x0))) * 0x64) + temp_r9;
    temp_r30_2 = temp_r30 + fn_8012608C(arg2) + (*(s16 *)((u8 *)arg1 + 0x22));
    (*(u16 *)((u8 *)arg0 + 0x70)) = temp_r30_2;
    temp_r0 = (*(s16 *)((u8 *)arg1 + 0x24));
    (*(u16 *)((u8 *)arg0 + 0x72)) = temp_r0;
    (*(u16 *)((u8 *)arg0 + 0x74)) = (s16) (temp_r30_2 + temp_r0);
    __asm__ volatile("" ::: "memory");
}
