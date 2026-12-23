/* Clears two camera flags and sets the base camera parameters to their defaults. */
#include "game.h"

/* Camera parameter block: 16 floats, at Game+0x1AF4 (base) and +0x1B34 (current). */
typedef struct {
    GameVec3 at;     /* +0x00: look-at point */
    GameVec3 eye;    /* +0x0C: fn_80004214 puts the eye value30 away from this point, turned by rot */
    GameVec3 rot;    /* +0x18 */
    f32 value24;
    f32 value28;
    f32 value2C;
    f32 value30;
    f32 value34;
    f32 value38;
    f32 value3C;
} CamParams;

/* The words of Game this function touches; game.h names only some of them. */
typedef struct {
    u8 pad0[0xA78];
    u32 flagsA78;
    u8 padA7C[0x1AF4 - 0xA7C];
    CamParams base;        /* 0x1AF4 */
    u8 pad1B34[0x1BF0 - 0x1B34];
    s32 counter1BF0;
    u8 pad1BF4[0x1BFC - 0x1BF4];
    f32 time1BFC;
    f32 value1C00;
    u8 pad1C04[0x1C68 - 0x1C04];
    f32 scale1C68;
} CamWork;
#define CAM ((CamWork *)lbl_803381B0)

void fn_800034A4(void) {
    CAM->base.at.x = 0.0f;
    CAM->base.at.y = 200.0f;
    CAM->base.at.z = 0.0f;
    CAM->base.eye.x = 0.0f;
    CAM->base.eye.y = 200.0f;
    CAM->base.eye.z = 0.0f;
    CAM->base.rot.x = 0.148353f;
    CAM->base.rot.y = 4.712389f;
    CAM->base.rot.z = 0.0f;
    CAM->base.value24 = 0.0f;
    CAM->base.value28 = 0.0f;
    CAM->base.value2C = 0.0f;
    CAM->base.value30 = 560.0f;
    CAM->base.value34 = 50.0f;
    CAM->base.value38 = 209.99998f;
    CAM->base.value3C = 110.0f;
    CAM->counter1BF0 = 0;
    CAM->scale1C68 = 1.0f;
    CAM->time1BFC = 1.0f;
    CAM->value1C00 = 1.0f;
    CAM->flagsA78 &= ~0x08000000;
    CAM->flagsA78 &= ~0x02000000;
}
