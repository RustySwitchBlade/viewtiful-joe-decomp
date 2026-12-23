#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
extern f32 lbl_801FF2C8[];
extern u8 lbl_8021E0E8[];
extern u8 lbl_8021E1B0[];
extern u8 lbl_8021E1E8[];

void fn_800AA66C(void *arg0) {
    u16 temp_r0;
    u8 temp_r0_2;

    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        ((void (**)(void *))lbl_8021E0E8)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        if ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 1) {
            (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) lbl_801FF2C8[0];
        }
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if (!((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021E1E8);
        fn_800DD9A0(arg0, lbl_8021E1B0);
    }
    fn_800DD4C4(arg0);
}
