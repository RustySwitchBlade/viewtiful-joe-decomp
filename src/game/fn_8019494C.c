#include "game.h"

typedef struct CameraWork {
    u8 pad0[0x19E8];
    GameVec3 position19E8;
    u8 pad19F4[0x1AB8 - 0x19F4];
    GameVec3 position1AB8;
    u8 pad1AC4[0x1AF4 - 0x1AC4];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
} CameraWork;

typedef struct Scene {
    u8 pad0[0x9C];
    u16 timer;
    u8 pad9E[0x30];
    u8 mode;
} Scene;

typedef struct Model {
    u8 pad0[0xA0];
    GameVec3 center;
} Model;

extern GameEntity lbl_802C6280;
GameEntity *fn_8009F844(s32);
void fn_801AF594(s32);
Model *fn_8019D610(u32, s32);

void fn_8019494C(Scene *scene)
{
    GameRecord2C *record = lbl_803381B0->records18;
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity;
    GameVec3 center;
    f32 offset;

    switch (scene->mode) {
    case 0:
        if (fn_8009F844(0) != NULL) {
            fn_801AF594(1);
            scene->timer = 100;
            scene->mode++;
        }
        break;
    case 1:
        if (--scene->timer & 0x8000) {
            lbl_803381B0->flagsA80 |= 0x20000000;
            entity = fn_8009F844(0);
            if (entity != NULL) {
                offset = player->position184.z - entity->position184.z;
                center = fn_8019D610(player->value84, 1)->center;
                offset *= 0.25f;
                ((CameraWork *)lbl_803381B0)->cameraTarget1AF4.z = center.z - offset;
                ((CameraWork *)lbl_803381B0)->cameraPos1B00.z = center.z - offset;
            }
        }
        break;
    }
    record->value18 = fn_800E91BC(&((CameraWork *)lbl_803381B0)->position1AB8,
                                  &((CameraWork *)lbl_803381B0)->position19E8);
}
