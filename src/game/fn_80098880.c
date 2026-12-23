#include "game.h"

void fn_800987A0(s32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FE620[];

void fn_80098880(void *arg0) {
    f32 temp_f31;
    s32 temp_r0;
    register void *temp_r30 asm("r30");

    temp_r30 = (*(s32 *)((u8 *)arg0 + 0x250));
    temp_f31 = lbl_803381B0->value52484;
    fn_800987A0(arg0);
    if ((s32) ((*(s32 *)((u8 *)temp_r30 + 0x90)) & 0xFFFF0000) == 0x01030000) {
        if (!(lbl_803381B0->flagsAAC & 0x04000000)) {
            fn_800FE8C0(arg0, 1, 1);
        }
    } else if ((s32) (u8) (*(s8 *)((u8 *)temp_r30 + 0x90)) == 2) {
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
    } else {
        fn_800FE8C0(arg0, 1, 1);
    }
    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x277));
    if (temp_r0 > 0x8CU) {
        (*(u8 *)((u8 *)arg0 + 0x277)) = 0x8CU;
        return;
    }
    (*(u8 *)((u8 *)arg0 + 0x277)) = (u8) (s32) ((temp_f31 * lbl_801FE620[0]) + (f32) (f64) temp_r0);
}
