#include "game.h"

GameEntity *fn_8009F8A4(s32, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8004D6D4(GameEntity *, u32, s32, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);

typedef struct Controller {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 pad92[0xA0 - 0x92];
    s16 timerA0;
    u8 padA2[0xD8 - 0xA2];
    GameEntity *objectD8;
    GameEntity *objectDC;
} Controller;

/* The one field of Game used here that game.h does not name. */
typedef struct CameraView {
    u8 pad0[0x1AF4];
    GameVec3 cameraTarget1AF4;
} CameraView;

#define CAMERA ((CameraView *)lbl_803381B0)

void fn_80142DE0(Controller *c) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *found;
    GameEntity *spawned;

    switch (c->state91) {
    case 0:
        found = fn_8009F8A4(0x27, 0);
        if (found == NULL) {
            break;
        }
        c->objectD8 = found;
        spawned = fn_8009F3C4(-1, 0x6B707, 12, 0, 0xFF, 3.1415927f, 0.0f, 0.0f,
                              found->owner1060->position184.z + 300.0f, 0x100201, 0xFF, 0);
        if (spawned == NULL) {
            break;
        }
        c->objectDC = spawned;
        fn_800FE8C0(spawned, 6, 0);
        fn_8004D6D4(c->objectDC, 0x80000003, 0, 0, 0);
        c->objectDC->value7EC = 28.0f;
        c->state91++;
        break;
    case 1:
        found = fn_8009F8A4(0x27, 1);
        if (found == NULL) {
            break;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8(2338.0f, 230.0f, 7974.0f, -0.2f, 5.48f, 560.0f);
        found->flags7A8 |= 0x80000000;
        c->state91++;
        break;
    case 2:
        c->objectDC->value7EC += step;
        c->objectDC->position184.z -= 4.0f;
        if (c->objectDC->position184.y == c->objectDC->referenceY) {
            c->objectDC->angle194 = 0.0f;
            fn_8004D6D4(c->objectDC, 0x80000000, 0, 1, 5);
            c->state91++;
        }
        break;
    case 3:
        fn_800FE8C0(c->objectD8, 1, 1);
        c->objectD8->offset268.z = 1.0f;
        c->timerA0 = 100;
        c->state91++;
        break;
    case 4:
        if (c->timerA0 > 34) {
            fn_800050EC(0, 0, 1);
            lbl_803381B0->flagsA78 |= 0x08000000;
            lbl_803381B0->value1BFC += 0.0001f;
            lbl_803381B0->value1C00 += 0.0001f;
            CAMERA->cameraTarget1AF4 = ((GameEntity *)c->objectD8->unk250)->vector19C;
            CAMERA->cameraTarget1AF4.y += 200.0f;
        }
        if (--c->timerA0 < 0) {
            fn_800FE8C0(c, 2, 0);
        }
        break;
    }
}
