#include "game.h"

void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FDC90[];
extern f32 lbl_801FDC94[];

void fn_8008BC4C(void *arg0) {
    register f32 temp_f13 asm("fr13");
    register f32 temp_f31 asm("fr31");
    register u8 temp_r11 asm("r11");

    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x92));
    temp_f31 = lbl_803381B0->value52484;
    switch ((s32) temp_r11) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x7E7)) = 1U;
        { register u8 next asm("r9"); next = temp_r11 + 1; (*(u8 *)((u8 *)arg0 + 0x92)) = next; }

    case 1:
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0) {
            fn_800FE8C0(arg0, 1, 0);
        }
        break;
    }
    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7EC));
    if (temp_f13 > lbl_801FDC90[0]) {
        { register f32 next asm("fr0"); next = (temp_f31 * lbl_801FDC94[0]) + temp_f13; (*(f32 *)((u8 *)arg0 + 0x7EC)) = next; }
    }
}
