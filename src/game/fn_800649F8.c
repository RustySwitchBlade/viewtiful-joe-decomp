#include "game.h"

void fn_800EA618(s32, s32, s32);
void fn_8019CE70(s32);
extern f32 lbl_8033810C;

typedef struct View0 { u8 pad0[0xC]; f32 vC; u8 pad10[0xC]; f32 v1C; u8 pad20[0xC]; f32 v2C; u8 pad30[0x30]; f32 v60; f32 v64; f32 v68; f32 v6C; f32 v70; f32 v74; u8 pad78[0x14]; s32 v8C; u8 pad90[0x2]; u8 v92; u8 pad93[0x11]; f32 vA4; u8 padA8[0x1CF]; u8 v277; u8 pad278[0x8C]; s32 v304; u8 pad308[0x4E4]; f32 v7EC; } View0;
typedef struct View1 { u8 pad0[0x70]; f32 v70; u8 pad74[0xFF4]; s32 v1068; } View1;
typedef struct View2 { u8 pad0[0x70]; f32 v70; } View2;
void fn_800649F8(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f11;
    f32 temp_f31;
    u8 temp_r9;
    void *temp_r29;

    temp_r9 = ((View0 *)arg1)->v92;
    temp_r29 = ((View1 *)arg0)->v1068;
    switch ((s32) temp_r9) {
    case 0:
        if ((s32) ((View0 *)arg1)->v304 != 0) {
            ((View0 *)arg1)->v304 = (s32) temp_r9;
            fn_8019CE70(0);
        }
        temp_f31 = 0.0f;
        ((View0 *)arg1)->v277 = -1;
        ((View0 *)arg1)->v8C = (s32) (((View0 *)arg1)->v8C | 0x10);
        ((View0 *)arg1)->v60 = (f32) ((View0 *)arg1)->vC;
        ((View0 *)arg1)->v64 = (f32) ((View0 *)arg1)->v1C;
        ((View0 *)arg1)->v6C = temp_f31;
        ((View0 *)arg1)->v68 = (f32) ((View0 *)arg1)->v2C;
        ((View0 *)arg1)->v70 = (f32) (((View0 *)arg1)->v70 + ((View2 *)temp_r29)->v70 + ((View1 *)arg0)->v70);
        ((View0 *)arg1)->v74 = temp_f31;
        fn_800EA618(arg1 + 0x250, 0, -2);
        ((View0 *)arg1)->v7EC = (f32) 40.0f;
        ((View0 *)arg1)->vA4 = temp_f31;
        ((View0 *)arg1)->v92 = (u8) (((View0 *)arg1)->v92 + 1);
        return;
    case 1:
        temp_f0 = ((View0 *)arg1)->v7EC - (lbl_8033810C * 1.8f);
        ((View0 *)arg1)->v7EC = temp_f0;
        if (temp_f0 < -20.0f) {
            ((View0 *)arg1)->v7EC = (f32) -20.0f;
        }
        temp_f11 = ((View0 *)arg1)->vA4 + (2.0f * lbl_8033810C);
        ((View0 *)arg1)->vA4 = temp_f11;
        ((View0 *)arg1)->v64 = (f32) ((((View0 *)arg1)->v7EC * lbl_8033810C) + ((View0 *)arg1)->v64);
        ((View0 *)arg1)->v60 = (f32) (((View0 *)arg1)->v60 - 10.0f);
        ((View0 *)arg1)->v6C = (f32) (((View0 *)arg1)->v6C + ((lbl_8033810C * 10.0f * 3.1415927f) / 180.0f));
        ((View0 *)arg1)->v277 = ((s8) (255.0f - temp_f11));
        if ((u8) ((s8) (255.0f - temp_f11)) <= 0x10U) {
            ((View0 *)arg1)->v8C = (s32) (((View0 *)arg1)->v8C & 0xFFFFFFFB);
        }
        return;
    }
}
