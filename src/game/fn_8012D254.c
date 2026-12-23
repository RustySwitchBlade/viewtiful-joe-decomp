#include "game.h"

void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
s32 fn_800F49B4(s32);

typedef struct View0 {
    u8 pad0[0x1AF4]; GameVec3 cameraTarget1AF4; GameVec3 cameraPos1B00; u8 pad1B0C[0xF0]; f32 v1BFC; f32 v1C00;
} View0;
typedef struct View1 { u8 pad0[0x91]; u8 v91; u8 pad92[0xA]; u16 v9C; u8 pad9E[0x30]; u8 vCE; } View1;
typedef struct View2 { u8 pad0[0x19C]; f32 v19C; f32 v1A0; f32 v1A4; } View2;
void fn_8012D254(void *arg0) {
    register s16 temp_r9_2 asm("r9");
    void *temp_r30;

    temp_r30 = fn_800F49B4(0x10);
    ((View0 *)lbl_803381B0)->v1BFC = (f32) 0.5f;
    lbl_803381B0->flagsA78 |= 0x08000000;
    ((View0 *)lbl_803381B0)->v1C00 = (f32) 0.5f;
    switch ((s32) (((View1 *)arg0)->vCE)) {
    case 0:
        ((View1 *)arg0)->v9C = 0xB4;
        ((View1 *)arg0)->vCE = (u8) ((((View1 *)arg0)->vCE) + 1);
        return;
    case 1:
        if ((s16) ((View1 *)arg0)->v9C == 0x8C) {
            lbl_803381B0->flagsA90 |= 0x02000000;
        }
        fn_800050EC(0, 0, 1);
        ((View0 *)lbl_803381B0)->cameraTarget1AF4.x = (f32) (((View2 *)temp_r30)->v19C + 0.0f);
        ((View0 *)lbl_803381B0)->cameraTarget1AF4.y = (f32) ((((View2 *)temp_r30)->v1A0 + 200.0f) - 300.0f);
        ((View0 *)lbl_803381B0)->cameraTarget1AF4.z = (f32) (((View2 *)temp_r30)->v1A4 + 0.0f);
        ((View0 *)lbl_803381B0)->cameraPos1B00.x = (f32) ((((View2 *)temp_r30)->v19C + 0.0f) - 400.0f);
        ((View0 *)lbl_803381B0)->cameraPos1B00.y = (f32) (((View2 *)temp_r30)->v1A0 + 200.0f);
        ((View0 *)lbl_803381B0)->cameraPos1B00.z = (f32) (((View2 *)temp_r30)->v1A4 + 0.0f);
        temp_r9_2 = (u16) ((View1 *)arg0)->v9C - 1;
        ((View1 *)arg0)->v9C = temp_r9_2;
        if (temp_r9_2 & 0x8000) {
            ((View1 *)arg0)->vCE = (u8) (((View1 *)arg0)->vCE + 1);
            return;
        }
        return;
    case 2:
        fn_800050EC(0, 3, 0);
        fn_80003480();
        ((View1 *)arg0)->vCE = 0U;
        ((View1 *)arg0)->v91 = (u8) (((View1 *)arg0)->v91 + 1);
        break;
    }
}
