#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
extern u8 lbl_8021E6B4[];

void fn_800B5BF0(void *arg0) {
    u16 temp_r0;
    u8 temp_r11;

    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r11 == 0) {
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_8021E6B4)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        } else {
            (*(u8 *)((u8 *)arg0 + 0x830)) = temp_r11;
        }
    } else if ((s32) temp_r11 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_800A402C(arg0);
    }
}
