#include "game.h"

void PSVECAdd(s32, GameVec3 *, s32);
f32 PSVECMag(GameVec3 *);
void PSVECScale(GameVec3 *, GameVec3 *, f32);
void fn_80032FC0(void *, void *, GameVec3 *);

typedef struct View0 { u8 pad0[0x60]; s32 v60; u8 pad64[0x2E]; u8 v92; u8 v93; u8 pad94[0x14]; f32 vA8; u8 padAC[0x6FC]; s32 v7A8; s32 v7AC; u8 pad7B0[0x80]; u8 v830; u8 pad831[0x1A3]; f32 v9D4; u8 pad9D8[0x608]; s32 vFE0; u8 padFE4[0x84]; s32 v1068; } View0;
typedef struct View1 { u8 pad0[0x4]; s32 v4; s32 v8; } View1;
typedef struct View2 { u8 pad0[0x4]; s32 v4; s32 v8; } View2;
typedef struct View3 { u8 pad0[0x60]; s32 v60; } View3;
typedef struct View4 { u8 pad0[0x4]; s32 v4; s32 v8; } View4;
typedef struct View5 { u8 pad0[0xB4]; f32 vB4; u8 padB8[0x54]; s32 v10C; } View5;
void fn_800A8974(void *arg0) {
    GameVec3 sp8;
    f32 temp_f31;
    void *temp_r29;
    void *temp_r30;
    void *temp_r9;
    void *temp_r9_2;

    temp_r30 = arg0 + 0x7AC;
    temp_r29 = arg0 + 0x60;
    temp_f31 = lbl_803381B0->value52484;
    ((View0 *)arg0)->v7A8 = (s32) (((View0 *)arg0)->v7A8 | 0x10);
    fn_80032FC0(temp_r30, temp_r29, &sp8);
    if (PSVECMag(&sp8) > (temp_f31 * 8.0f)) {
        fn_800EA3D0(&sp8, &sp8);
        PSVECScale(&sp8, &sp8, (temp_f31 * 8.0f));
        PSVECAdd(temp_r29, &sp8, temp_r29);
        return;
    }
    if ((s32) ((View0 *)arg0)->v830 != 0xFF) {
        ((View0 *)arg0)->v7A8 = (s32) (((View0 *)arg0)->v7A8 & 0xFFFFFFEF);
    }
    ((View5 *)((View0 *)arg0)->vFE0)->v10C = 0;
    ((View5 *)((View0 *)arg0)->vFE0)->vB4 = (f32) 255.0f;
    { s32 ax, ay, az; ax = ((View0 *)arg0)->v7AC; ay = ((View2 *)temp_r30)->v4; az = ((View2 *)temp_r30)->v8; ((View0 *)arg0)->v60 = ax; ((View1 *)temp_r29)->v4 = ay; ((View1 *)temp_r29)->v8 = az; }
    temp_r9 = ((View0 *)arg0)->v1068;
    temp_r9_2 = temp_r9 + 0x60;
    { s32 bx, by, bz; bx = ((View3 *)temp_r9)->v60; by = ((View4 *)temp_r9_2)->v4; bz = ((View4 *)temp_r9_2)->v8; ((View0 *)arg0)->v7AC = bx; ((View2 *)temp_r30)->v4 = by; ((View2 *)temp_r30)->v8 = bz; }
    ((View0 *)arg0)->v93 = 0;
    ((View0 *)arg0)->v9D4 = (f32) 0.0f;
    ((View0 *)arg0)->vA8 = (f32) 0.0f;
    ((View0 *)arg0)->v92 = (u8) (((View0 *)arg0)->v92 + 1);
}
