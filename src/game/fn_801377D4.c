#include "game.h"

typedef struct CameraWork {
    u8 pad0[0x1AF4];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
} CameraWork;

typedef struct Scene {
    u8 pad0[0x9C];
    u16 timer;
    u8 pad9E[0x30];
    u8 mode;
} Scene;

extern GameEntity lbl_802C6280;
GameEntity *fn_8009F844(s32);
void fn_800050EC(s32, s32, s32);

void fn_801377D4(Scene *scene)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity;
    CameraWork *camera;

    lbl_803381B0->value1BFC = 0.5f;
    lbl_803381B0->value1C00 = 0.5f;
    lbl_803381B0->flagsA78 |= 0x08000000;
    switch (scene->mode) {
    case 0:
        break;
    case 1:
        if (--scene->timer & 0x8000) {
            entity = fn_8009F844(0x1D);
            if (entity != NULL) {
                fn_800050EC(0, 0, 1);
                camera = (CameraWork *)lbl_803381B0;
                camera->cameraTarget1AF4.x = entity->vector19C.x + 0.0f;
                camera->cameraTarget1AF4.y = entity->vector19C.y + 200.0f - 200.0f;
                camera->cameraTarget1AF4.z = entity->vector19C.z + 0.0f;
                camera->cameraPos1B00.x = player->vector19C.x + 0.0f + 400.0f;
                camera->cameraPos1B00.y = player->vector19C.y + 200.0f;
                camera->cameraPos1B00.z = player->vector19C.z + 0.0f;
            }
        }
        break;
    }
}
