#include "game.h"

void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FDE60[];
extern f32 lbl_801FDE64[];
extern f32 lbl_801FDE68[];
extern f32 lbl_801FDE6C[];

void fn_8008DC48(void *arg0) {
    f32 temp_f12;
    f32 temp_f13;
    f32 var_f0;
    register f32 var_f0_2 asm("fr0");
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f12 = lbl_803381B0->value52484;
    switch ((s32) temp_r0) {
    case 0:
        if ((*(f32 *)((u8 *)arg0 + 0x828)) > (*(f32 *)((u8 *)arg0 + 0x68))) {
            var_f0 = lbl_801FDE60[0];
        } else {
            var_f0 = lbl_801FDE64[0];
        }
        (*(f32 *)((u8 *)arg0 + 0x7B4)) = var_f0;
        __asm__ volatile("" ::: "memory");
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7B4));
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x68)) + temp_f13);
        if ((*(s32 *)((u8 *)arg0 + 0x174)) & 0x40) {
            var_f0_2 = temp_f13 - (temp_f12 * lbl_801FDE68[0]);
        } else {
            var_f0_2 = temp_f13 - temp_f12;
        }
        (*(f32 *)((u8 *)arg0 + 0x7B4)) = var_f0_2;
        __asm__ volatile("" ::: "memory");
        if (((*(f32 *)((u8 *)arg0 + 0x7B4)) <= lbl_801FDE6C[0])) {
            fn_800FE8C0(arg0, 1, 0);
        }
        return;
    }
}
