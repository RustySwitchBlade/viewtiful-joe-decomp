#include "game.h"

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_8009FEC0(s32, s32, s32);
void fn_800FE8C0(s32, s32, s32);
s32 fn_80129E1C(s32, s32, s32);
void fn_8018A344(s32, s32);

void fn_801639D0(void *arg0) {
    f32 temp_f0;
    s32 temp_r9_2;
    u8 temp_r0;
    void *temp_r11;
    void *temp_r30;
    void *temp_r9;
    void *temp_r9_3;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x91));
    temp_r30 = (*(s32 *)((u8 *)arg0 + 0xD8));
    temp_r9 = (*(s32 *)((u8 *)arg0 + 0xE0));
    switch ((s32) temp_r0) {
    case 0:
        temp_r9_2 = (*(s32 *)((u8 *)temp_r30 + 0x790)) & 0x40000;
        if (temp_r9_2 != 0) {
            fn_8018A344(3, 0);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(393.0f, -1009.0f, 11586.0f, 0.15f, 5.79f, 760.0f);
            fn_8009FEC0(0xD3, 4, 6);
            fn_8009FEC0(0xAF, 3, 6);
            fn_8009FEC0(0x75, 3, 6);
            *(GameVec3 *)((u8 *)arg0 + 0xB4) = *(GameVec3 *)((u8 *)temp_r30 + 0x60);
            (*(f32 *)((u8 *)arg0 + 0xB8)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB8)) + 480.0f);
            (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 8.0f;
            fn_80005378(2, 0x3C, 3.0f);
            fn_80129E1C(temp_r30, 0, 0);
            (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
            return;
        }
        return;
    case 1:
        (*(f32 *)((u8 *)temp_r30 + 0x188)) = (f32) ((*(f32 *)((u8 *)temp_r30 + 0x188)) + (*(f32 *)((u8 *)arg0 + 0xA4)));
        (*(f32 *)((u8 *)temp_r9 + 0x188)) = (f32) ((*(f32 *)((u8 *)temp_r9 + 0x188)) + (*(f32 *)((u8 *)arg0 + 0xA4)));
        if ((*(f32 *)((u8 *)temp_r30 + 0x188)) >= (*(f32 *)((u8 *)arg0 + 0xB8))) {
            fn_80129E1C(temp_r30, 1, 0);
            fn_80005378(2, 0xF, 20.0f);
            (*(f32 *)((u8 *)arg0 + 0xA8)) = (f32) 60.0f;
            (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
        }
        break;
    case 2:
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA8)) - 1.0f;
        (*(f32 *)((u8 *)arg0 + 0xA8)) = temp_f0;
        if (temp_f0 < 0.0f) {
            fn_800FE8C0(arg0, 2, 0);
        }
        break;
    }
}
