#include "game.h"

void *fn_800C503C(s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);
extern f32 lbl_801F9A1C[];
extern f32 lbl_801F9A20[];

typedef struct View0 { u8 pad0[0x78]; f32 v78; u8 pad7C[0x8]; s32 v84; u8 pad88[0x774]; s32 v7FC; u8 pad800[0x34]; s32 v834; u8 pad838[0x4]; s32 v83C; s32 v840; s32 v844; s32 v848; u8 pad84C[0x764]; u16 vFB0; } View0;
typedef struct View1 { u8 pad0[0x98]; f32 v98; } View1;
typedef struct View2 { u8 pad0[0x98]; f32 v98; } View2;
typedef struct View3 { u8 pad0[0x98]; f32 v98; } View3;
typedef struct View4 { u8 pad0[0x98]; f32 v98; } View4;
typedef struct View5 { u8 pad0[0x98]; f32 v98; } View5;
void fn_80044CDC(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;

    fn_80129D10(0, 0x46);
    ((View0 *)arg0)->vFB0 = 0x708;
    if (lbl_803381B0->flagsAA4 & 0x08000000) {
        ((View0 *)arg0)->vFB0 = 0xE10;
    }
    if ((s32) ((View0 *)arg0)->v7FC == 0) {
        ((View0 *)arg0)->v7FC = fn_80129D10(0, 0x49);
    }
    if ((void *) ((View0 *)arg0)->v834 == NULL) {
        temp_r3 = fn_800C503C(0x105, 3, ((View0 *)arg0)->v84, 4);
        ((View0 *)arg0)->v834 = temp_r3;
        if (temp_r3 != NULL) {
            ((View1 *)temp_r3)->v98 = (f32) (((View0 *)arg0)->v78 * lbl_801F9A1C[0]);
        }
    }
    if ((void *) ((View0 *)arg0)->v83C == NULL) {
        temp_r3_2 = fn_800C503C(0x105, 3, ((View0 *)arg0)->v84, 0xC);
        ((View0 *)arg0)->v83C = temp_r3_2;
        if (temp_r3_2 != NULL) {
            ((View2 *)temp_r3_2)->v98 = (f32) (((View0 *)arg0)->v78 * lbl_801F9A20[0]);
        }
    }
    if ((void *) ((View0 *)arg0)->v840 == NULL) {
        temp_r3_3 = fn_800C503C(0x105, 3, ((View0 *)arg0)->v84, 8);
        ((View0 *)arg0)->v840 = temp_r3_3;
        if (temp_r3_3 != NULL) {
            ((View3 *)temp_r3_3)->v98 = (f32) (((View0 *)arg0)->v78 * lbl_801F9A20[0]);
        }
    }
    if ((void *) ((View0 *)arg0)->v844 == NULL) {
        temp_r3_4 = fn_800C503C(0x105, 3, ((View0 *)arg0)->v84, 0x13);
        ((View0 *)arg0)->v844 = temp_r3_4;
        if (temp_r3_4 != NULL) {
            ((View4 *)temp_r3_4)->v98 = (f32) (((View0 *)arg0)->v78 * lbl_801F9A20[0]);
        }
    }
    if ((void *) ((View0 *)arg0)->v848 == NULL) {
        temp_r3_5 = fn_800C503C(0x105, 3, ((View0 *)arg0)->v84, 0x10);
        ((View0 *)arg0)->v848 = temp_r3_5;
        if (temp_r3_5 != NULL) {
            ((View5 *)temp_r3_5)->v98 = (f32) (((View0 *)arg0)->v78 * lbl_801F9A20[0]);
        }
    }
}
