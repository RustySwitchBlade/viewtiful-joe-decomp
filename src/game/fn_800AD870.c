#include "game.h"

void fn_800A270C(s32, s32);
void fn_800B58B0(void);
void fn_800C5430(s32);
void fn_800FE8C0(s32, s32, s32);
void fn_8018D940(s32, s32, s32);
void fn_8019C5C0(s32);

void fn_800AD870(void *arg0) {
    void *temp_r30;
    void *temp_r30_2;

    temp_r30 = arg0 + 0x5E8;
    if (((s16) (*(s16 *)((u8 *)temp_r30 + 0x102)) != 0) && ((s32) (*(u8 *)((u8 *)arg0 + 0x830)) != 0xFF)) {
        (*(u8 *)((u8 *)arg0 + 0xFA8)) = 1;
        (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 100.0f;
        if ((u32) ((*(u8 *)((u8 *)arg0 + 0x91)) - 0x13) <= 1U) {
            fn_800B58B0();
        }
        { s32 temp_value = (*(s32 *)((u8 *)arg0 + 0x1068)); if (temp_value != 0) {
            fn_8019C5C0(temp_value);
            (*(s32 *)((u8 *)arg0 + 0x1068)) = 0;
            fn_800C5430(0x2B8);
        } }
        *(s16 *)((u8 *)arg0 + 0x9B4) &= ~7;
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFDF);
        temp_r30_2 = (*(s32 *)((u8 *)temp_r30 + 0xC0));
        if ((*(s32 *)((u8 *)temp_r30_2 + 0x5C)) & 4) {
            fn_800A270C(arg0, 0x64);
            if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) <= 0) {
                fn_800FE8C0(arg0, 3, 0);
                return;
            }
            fn_800FE8C0(arg0, 1, 0x10);
            return;
        }
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x1041)) == 1) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                fn_800FE8C0(arg0, 1, 0x1B);
                return;
            }
            fn_800FE8C0(arg0, 1, 0x1A);
            return;
        }
        if ((*(s32 *)((u8 *)temp_r30_2 + 0x38)) & 0x20000) {
            fn_800A270C(arg0, 0x32);
        } else {
            fn_800A270C(arg0, 0x1E);
        }
        if ((*(s32 *)((u8 *)temp_r30_2 + 0x38)) & 0x100) {
            fn_8018D940(arg0, 0, 0);
            fn_800FE8C0(arg0, 2, 7);
        } else if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_800FE8C0(arg0, 2, 3);
        } else {
            fn_800FE8C0(arg0, 2, 0);
        }
        (*(u8 *)((u8 *)arg0 + 0x830)) = 0U;
        if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) <= 0) {
            fn_800FE8C0(arg0, 3, 0);
        }
    }
}
