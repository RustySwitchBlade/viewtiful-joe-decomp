#include "game.h"

void fn_8009A240(s32);
s32 fn_800A1C24(s32, s32);
void fn_800A28EC(s32, s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
void fn_800DD9A0(s32, s32);
void fn_8019CAC0(s32);
extern f32 lbl_801FE750[];
extern u8 lbl_8021C944[];
extern u8 lbl_8021C9FC[];

void fn_80099F94(void *arg0) {
    s32 temp_r0_3;
    s32 temp_r30;
    u16 temp_r0;
    u8 temp_r0_2;

    temp_r30 = (*(s16 *)((u8 *)arg0 + 0x9B6)) & 1;
    (*(f32 *)((u8 *)arg0 + 0x100)) = (f32) lbl_803381B0->value52478;
    if (temp_r30 != 0) {
        if ((s32) (*(s32 *)((u8 *)arg0 + 0xFE0)) == 0) {
            fn_8009A240(arg0);
        }
    } else {
        fn_8019CAC0((*(s32 *)((u8 *)arg0 + 0xFE0)));
        (*(s32 *)((u8 *)arg0 + 0xFE0)) = temp_r30;
    }
    temp_r0 = lbl_803381B0->value52430;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        if (((*(f32 *)((u8 *)arg0 + 0x64)) > (*(f32 *)((u8 *)arg0 + 0x2E0))) && (((s32) (*(u8 *)((u8 *)arg0 + 0x94)) != 0xB9) || ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0x4000))) {
            (*(f32 *)((u8 *)arg0 + 0x64)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
            (*(f32 *)((u8 *)arg0 + 0x260)) = (*(f32 *)((u8 *)arg0 + 0x2E0));
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            ((void (**)(void *))lbl_8021C944)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        } else {
            (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
        }
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    temp_r0_3 = (*(s32 *)((u8 *)arg0 + 0x7A8));
    if (temp_r0_3 < 0) {
        if (fn_800A1C24(arg0, 0x96) == 0) {
            lbl_803381B0->value1BC8 = lbl_801FE750[0];
            lbl_803381B0->flagsA78 &= 0xFF7FFFFF;
        }
        fn_800A402C(arg0);
        return;
    }
    if (!(temp_r0_3 & 0x10)) {
        fn_800DD9A0(arg0, lbl_8021C9FC);
    }
    fn_800DD4C4(arg0);
}
