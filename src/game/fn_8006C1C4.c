#include "game.h"

void fn_800A402C(s32);
void fn_800DD4C4(s32);
extern f32 lbl_801FBD80[];
extern u8 lbl_80218DF4[];

void fn_8006C1C4(void *arg0) {
    u16 temp_r0;
    u8 temp_r11;

    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r11 == 0) {
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_80218DF4)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        } else {
            (*(u8 *)((u8 *)arg0 + 0x830)) = temp_r11;
        }
        if ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 1) {
            (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) lbl_801FBD80[0];
        }
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_800A402C(arg0);
        return;
    }
    fn_800DD4C4(arg0);
}
