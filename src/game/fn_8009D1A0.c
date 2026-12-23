#include "game.h"

void fn_800A28EC(s32, s32);
void fn_800A3E60(s32, s32, s32);
void fn_800A3EB0(s32);
void fn_800A402C(s32);
void fn_800DD4C4(s32);
extern u8 lbl_8021CC10[];
extern u8 lbl_8021CD98[];
extern u8 lbl_8021CE40[];
extern f32 lbl_80338164;

void fn_8009D1A0(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    u16 temp_r0;
    u8 temp_r0_2;
    s32 temp_r0_3;

    temp_r0 = lbl_803381B0->value52430;
    lbl_80338164 = lbl_803381B0->value52484;
    if ((s32) temp_r0 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x15B)) = (u8) temp_r0;
    }
    temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x15B));
    if ((s32) temp_r0_2 == 0) {
        ((void (**)(void *))lbl_8021CE40)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    } else if ((s32) temp_r0_2 == 2) {
        fn_800A28EC(arg0, 0);
    }
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_800A402C(arg0);
        return;
    }
    temp_r0_3 = (*(u8 *)((u8 *)arg0 + 0x95));
    if (((s32) temp_r0_3 >= 0) && (((s32) temp_r0_3 <= 1) || ((s32) temp_r0_3 == 4))) {
        (*(u16 *)((u8 *)arg0 + 0x1050)) = 0x64;
    }
    if (!((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x10)) {
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) != 0x56) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
                fn_800A3E60(arg0, lbl_8021CC10, 7);
            }
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
                fn_800A3E60(arg0, lbl_8021CD98, 3);
            }
        } else {
            fn_800A3E60(arg0, lbl_8021CC10, 2);
        }
        if (((s32) player->kind90 == 1) && ((u32) (player->state91 - 0xD) <= 1U)) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 2) {
                fn_800A3E60(arg0, lbl_8021CD98, 3);
            }
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 3) {
                fn_800A3E60(arg0, lbl_8021CD98, 3);
            }
        }
    }
    fn_800A3EB0(arg0);
    fn_800DD4C4(arg0);
}
