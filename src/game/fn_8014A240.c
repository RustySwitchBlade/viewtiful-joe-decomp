#include "game.h"

void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void *fn_800F49B4(s32);

typedef struct View0 {
    u8 pad0[0x1AF4]; GameVec3 cameraTarget1AF4; GameVec3 cameraPos1B00; u8 pad1B0C[0xF0]; f32 v1BFC; f32 v1C00;
} View0;
typedef struct View1 { u8 pad0[0x92]; u8 v92; u8 pad93[0x9]; u16 v9C; u8 pad9E[0x30]; u8 vCE; } View1;
typedef struct View2 { u8 pad0[0x19C]; f32 v19C; f32 v1A0; f32 v1A4; } View2;
void fn_8014A240(void *arg0) {
    register u16 temp_r9 asm("r9");
    u8 temp_r0;
    void *temp_r3;

    ((View0 *)lbl_803381B0)->v1BFC = (f32) 0.5f;
    lbl_803381B0->flagsA78 |= 0x08000000;
    ((View0 *)lbl_803381B0)->v1C00 = (f32) 0.5f;
    temp_r0 = ((View1 *)arg0)->vCE;
    switch ((s32) temp_r0) {
    case 0:
        temp_r3 = fn_800F49B4(0x1F);
        if (!(temp_r3 != NULL)) {
        return;
        } else {
            fn_800E28FC(0x14000000, 0xFF, 0, 0x28, 0);
            fn_80003480();
            ((View0 *)lbl_803381B0)->cameraTarget1AF4.x =
                (f32) (((View0 *)lbl_803381B0)->cameraTarget1AF4.x + ((View2 *)temp_r3)->v19C);
            ((View0 *)lbl_803381B0)->cameraTarget1AF4.y =
                (f32) (((View0 *)lbl_803381B0)->cameraTarget1AF4.y + ((((View2 *)temp_r3)->v1A0 - 100.0f) + 120.0f));
            ((View0 *)lbl_803381B0)->cameraTarget1AF4.z =
                (f32) (((View0 *)lbl_803381B0)->cameraTarget1AF4.z + (((View2 *)temp_r3)->v1A4 + 260.0f));
            ((View0 *)lbl_803381B0)->cameraPos1B00.x =
                (f32) (((View0 *)lbl_803381B0)->cameraPos1B00.x + ((View2 *)temp_r3)->v19C);
            ((View0 *)lbl_803381B0)->cameraPos1B00.y =
                (f32) (((View0 *)lbl_803381B0)->cameraPos1B00.y + ((((View2 *)temp_r3)->v1A0 - 100.0f) + 360.0f));
            ((View0 *)lbl_803381B0)->cameraPos1B00.z =
                (f32) (((View0 *)lbl_803381B0)->cameraPos1B00.z + (((View2 *)temp_r3)->v1A4 + 360.0f + 600.0f));
            fn_800050EC(0, 0, 0);
            ((View1 *)arg0)->v9C = 0x78U;
            ((View1 *)arg0)->vCE = (u8) (((View1 *)arg0)->vCE + 1);
        }
        break;
    case 1:
        fn_800050EC(0, 0, 1);
        ((View0 *)lbl_803381B0)->cameraTarget1AF4.y = (f32) (((View0 *)lbl_803381B0)->cameraTarget1AF4.y - 1.0f);
        ((View0 *)lbl_803381B0)->cameraPos1B00.y = (f32) (((View0 *)lbl_803381B0)->cameraPos1B00.y - 3.0f);
        ((View0 *)lbl_803381B0)->cameraPos1B00.z = (f32) (((View0 *)lbl_803381B0)->cameraPos1B00.z - 5.0f);
        temp_r9 = ((View1 *)arg0)->v9C - 1;
        ((View1 *)arg0)->v9C = temp_r9;
        if (temp_r9 & 0x8000) {
            ((View1 *)arg0)->vCE = (u8) (((View1 *)arg0)->vCE + 1);
            ((View1 *)arg0)->v92 = (u8) (((View1 *)arg0)->v92 + 1);
        }
        break;
    }
}
