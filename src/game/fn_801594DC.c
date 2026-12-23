#include "game.h"

void *fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_8009F65C(s32);
void fn_8009FEC0(s32, s32, s32);
void *fn_800F49B4(s32);
void fn_800FE8C0(s32, s32, s32);
void fn_8012A1C0(s32);
void fn_8018A344(s32, s32);
extern u8 lbl_802437C0[];

typedef struct View0 { u8 pad0[0xD8]; s32 vD8; u8 padDC[0xC4]; u16 v1A0; } View0;
typedef struct View1 { u8 pad0[0x64]; f32 v64; u8 pad68[0x120]; f32 v188; u8 pad18C[0x2C]; f32 v1B8; u8 pad1BC[0xA4]; f32 v260; } View1;
typedef struct View2 { u8 pad0[0x124]; s32 v124; } View2;
typedef struct View3 { u8 pad0[0xE4]; s32 vE4; u8 padE8[0x6C0]; s32 v7A8; } View3;
void fn_801594DC(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;

    fn_8009F65C(1);
    temp_r3 = fn_8009F3C4(-1, 0x6B707, 3, 0, 0xFF, 0x300201, 0xFF, 0, 3.1415927f, 0.0f, -300.0f, 3000.0f);
    ((View0 *)arg0)->vD8 = temp_r3;
    if (temp_r3 != NULL) {
        temp_r3_2 = fn_800F49B4(0x2F);
        if (temp_r3_2 != NULL) {
            ((View1 *)temp_r3_2)->v64 = (f32) 0.0f;
            ((View1 *)temp_r3_2)->v260 = (f32) 0.0f;
            ((View1 *)temp_r3_2)->v1B8 = (f32) 0.0f;
            ((View1 *)temp_r3_2)->v188 = (f32) 0.0f;
            ((View2 *)lbl_803381B0)->v124 = (s32) (((((View2 *)lbl_803381B0)->v124 & 0xDFFFFFFF) | 0x10000000) & 0xF7FFFFFF);
        }
        fn_8012A1C0(0);
        fn_800FE8C0(temp_r3, 6, 0);
        fn_8018A344(1, 1);
        fn_8009FEC0(3, 3, 6);
        fn_8009FEC0(0x36, 4, 6);
        fn_8009FEC0(0x9C, 4, 6);
        fn_8009FEC0(0x9D, 4, 6);
        fn_8009FEC0(0x2F, 4, 6);
        fn_8009FEC0(0x3B, 4, 6);
        fn_8009FEC0(0x3C, 4, 6);
        ((View3 *)temp_r3)->vE4 = lbl_802437C0;
        ((View3 *)temp_r3)->v7A8 = (s32) ((((View3 *)temp_r3)->v7A8 | 0x20) & 0xFFFFFFFE);
        ((View0 *)arg0)->v1A0 = 1;
        fn_800FE8C0(arg0, 1, 0);
    }
}
