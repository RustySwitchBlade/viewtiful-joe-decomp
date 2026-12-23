#include "game.h"

void fn_80015054(s32, s32);
void fn_80044CDC(s32);
void fn_800A26D0(s32);
s32 fn_800A28E8(s32);
void *fn_800C503C(s32, s32, s32, s32);
s32 fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_800E36CC(s32);
void fn_800FE8C0(s32, s32, s32);
void fn_80129E1C(s32, s32, s32);
s32 fn_8019D630(void);

void fn_800445D8(void *arg0) {
    s32 temp_r11;
    s32 temp_r9;
    u8 temp_r30;
    void *temp_r3;

    temp_r30 = (*(u8 *)((u8 *)arg0 + 0x92));
    (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) (lbl_803381B0->value52484 * 0.9f);
    switch ((s32) temp_r30) {
    case 0:
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x200;
        if (temp_r9 != 0) {
            fn_80044CDC(arg0);
        }
        fn_80015054(arg0, 0);
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x1041)) == 1) {
            fn_800A26D0(arg0);
        }
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x1041)) == 2) {
            fn_800A26D0(arg0);
        }
        fn_80129E1C(arg0, 3, 0);
        if (((*(f32 *)((u8 *)arg0 + 0x7DC)) <= 0.0f)) {
            (*(u16 *)((u8 *)arg0 + 0xFB4)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xFB4)) + fn_800A28E8(0x96));
        }
        (*(u8 *)((u8 *)arg0 + 0x830)) = temp_r30;
        fn_800E348C(arg0, 0x5C, 0, 0, 1);
        (*(u8 *)((u8 *)arg0 + 0x7E7)) = 1;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        if (fn_800E36CC(arg0) != 0) {
            if ((s16) (*(s16 *)((u8 *)arg0 + 0x1050)) > 0) {
                (*(u8 *)((u8 *)arg0 + 0x830)) = 0U;
            }
            if (((s16) (*(u16 *)((u8 *)arg0 + 0xFB4)) > 0x1C1) || ((s32) (*(u8 *)((u8 *)arg0 + 0x1041)) == 1)) {
                if ((*(u8 *)((u8 *)arg0 + 0x95)) & 1) {
                    fn_800FE8C0(arg0, 1, 3);
                } else {
                    fn_800FE8C0(arg0, 1, 2);
                }
                (*(u8 *)((u8 *)arg0 + 0x7D7)) = (s8) ((fn_8019D630() & 1) + 1);
                return;
            }
            fn_800FE8C0(arg0, 1, 1);
            return;
        }
        return;
    case 2:
        fn_800E348C(arg0, 0x5C, 0, 0, 1);
        if ((u32) (fn_8019D630() & 3) > 1U) {
            fn_80129E1C(arg0, 3, 0);
        }
        temp_r3 = fn_800C503C(0x107, 1, (*(s32 *)((u8 *)arg0 + 0x84)), 4);
        if (temp_r3 != NULL) {
            temp_r11 = (*(s32 *)((u8 *)temp_r3 + 0xD0));
            (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) (temp_r11 | 0x2008);
            if ((*(f32 *)((u8 *)arg0 + 0x70)) >= 1.5707964f) {
                (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) (temp_r11 | 0x200C);
            }
            (*(f32 *)((u8 *)temp_r3 + 0x238)) = (f32) 10.0f;
            (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 1.2f;
        }
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 3:
        if (fn_800E36CC(arg0) != 0) {
            (*(u8 *)((u8 *)arg0 + 0x830)) = 0U;
            if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) <= 0) {
                fn_800FE8C0(arg0, 3, 0);
                return;
            }
            fn_800FE8C0(arg0, 1, 1);
        }
        break;
    }
}
