#include "game.h"

f32 fn_800E9F74(s32, f32);
extern u8 lbl_802170C8[];

void fn_8004CD88(void *arg0) {
    f32 temp_f31;

    temp_f31 = lbl_803381B0->value52484;
    ((void (**)(void *))lbl_802170C8)[(*(u8 *)((u8 *)arg0 + 0x92))](arg0);
    (*(f32 *)((u8 *)arg0 + 0xA4)) = fn_800E9F74(2, (*(f32 *)((u8 *)arg0 + 0xA4)) - temp_f31);
}
