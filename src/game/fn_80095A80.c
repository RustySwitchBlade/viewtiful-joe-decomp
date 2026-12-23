#include "game.h"

void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern u8 lbl_8021C550[];

/* fn_8009594C's constant, read there by name: it fills the 8-aligned start of this pool. */
const f32 lbl_801FE3D0 __attribute__((section(".rodata"))) = 0.0f;

void fn_80095A80(void *arg0) {
    register f32 temp_f0 asm("fr0");
    register f32 var_f0 asm("fr0");
    register f32 var_f13 asm("fr13");

    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 10000.0f;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF68FF) | 0x20100000 | 0x10);
    fn_800DD9A0(arg0, lbl_8021C550);
    (*(u16 *)((u8 *)arg0 + 0xA0)) = 0;
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0xA;
    if ((s16) (*(s16 *)((u8 *)arg0 + 0xA2)) == 0) {
        var_f0 = (f32) (f64) (*(u16 *)((u8 *)arg0 + 0x98));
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
                (*(f32 *)((u8 *)arg0 + 0x70)) = temp_f0;
                var_f13 = temp_f0;
            } while ((var_f13 <= -3.1415927f));
        }
    } else {
        (*(f32 *)((u8 *)arg0 + 0x70)) = (f32) 0.0f;
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        (*(f32 *)((u8 *)arg0 + 0x80)) = (f32) 0.5f;
        (*(f32 *)((u8 *)arg0 + 0x78)) = (f32) 0.5f;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)arg0 + 0x7C)) = (f32) 0.5f;
    }
    (*(u8 *)((u8 *)arg0 + 0x274)) = 0xF7;
    (*(u8 *)((u8 *)arg0 + 0x275)) = 0xD6;
    (*(u8 *)((u8 *)arg0 + 0x276)) = 0x1B;
    fn_800FE8C0(arg0, 1, 0);
}

/* fn_80095BE4's first constant (3 degrees), read there by name: it fills the 8-aligned end of this pool. */
const f32 lbl_801FE3F4 __attribute__((section(".rodata"))) = 0.05235987901687622f;
