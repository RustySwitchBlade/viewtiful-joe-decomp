#include "game.h"

s32 fn_800C3358(s32, s32);
void fn_800DD9A0(s32, s32);
s32 fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_800E36CC(s32);
void fn_800E9668(s32, s32);
s32 fn_800FE750(s32, u8, u8);
void fn_800FE8C0(s32, s32, s32);
void fn_8010F614(s32, s32, s32, s32);
void fn_8010FE0C(s32, s32);
void fn_8010FF68(s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8019CAC0(s32);
void fn_8019D93C(s32);
extern u8 lbl_80226DA8[];
extern u8 lbl_80226F68[];
extern u8 lbl_80226FA0[];
extern u8 lbl_80227420[];
extern s32 lbl_8026E954[];

void fn_80102548(void *arg0) {
    f32 var_f0;
    s32 temp_r30;
    s32 temp_r3;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r0) {
    case 0:
        fn_800E348C(arg0, 0x52, 0, 0x10, 2);
        fn_80129D10(0, 5);
        fn_80129D10(0, 0x4F);
        fn_8010F614(arg0, 0, 1, 1);
        if (lbl_8026E954[0] & 0x04010000) {
            var_f0 = 3.1415927f;
            goto block_7;
        }
        if (lbl_8026E954[0] & 0x08020000) {
            var_f0 = 0.0f;
block_7:
            (*(f32 *)((u8 *)arg0 + 0x70)) = var_f0;
            __asm__ volatile("" ::: "memory");
            (*(f32 *)((u8 *)arg0 + 0x2EC)) = var_f0;
        } else {
            (*(f32 *)((u8 *)arg0 + 0x70)) = (f32) (*(f32 *)((u8 *)arg0 + 0x2EC));
        }
        fn_8010FE0C(arg0, 2);
        (*(u16 *)((u8 *)arg0 + 0x10D4)) = 0;
        (*(f32 *)((u8 *)arg0 + 0x10F0)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        (*(u8 *)((u8 *)arg0 + 0x796)) = 0;

    case 1:
        if ((*(f32 *)((u8 *)arg0 + 0x64)) > ((*(f32 *)((u8 *)arg0 + 0x2D4)) + 20.0f)) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0) {
                (*(u8 *)((u8 *)arg0 + 0x7E7)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x7E7)) | 1);
            }
        }
        if (fn_800E36CC(arg0) != 0) {
            fn_8010F614(arg0, 0, 0, 0);
            if (((*(f32 *)((u8 *)arg0 + 0x64)) > ((*(f32 *)((u8 *)arg0 + 0x2D4)) + 20.0f)) && ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0)) {
                fn_800FE8C0(arg0, 1, 0xF);
            } else {
                fn_8019D93C(arg0);
                fn_800FE8C0(arg0, 1, 5);
            }
        }
        fn_800E9668(arg0, arg0 + 0x268);
        if (fn_800FE750(arg0, lbl_80227420[4], lbl_80227420[5]) != 0) {
            fn_800DD9A0(arg0, lbl_80226F68);
            fn_800DD9A0(arg0, lbl_80226DA8);
            fn_800DD9A0(arg0, lbl_80226FA0);
        }
        temp_r3 = fn_800FE750(arg0, 0U, lbl_80227420[5]);
        if (temp_r3 != 0) {
            fn_8010FF68(arg0, 2);
            return;
        }
        temp_r30 = (*(s32 *)((u8 *)arg0 + 0x1070));
        if (temp_r30 != 0) {
            if (fn_800C3358(temp_r30, 0x163) != 0) {
                fn_8019CAC0(temp_r30);
            }
            (*(s32 *)((u8 *)arg0 + 0x1070)) = temp_r3;
        }
        return;
    }
}
