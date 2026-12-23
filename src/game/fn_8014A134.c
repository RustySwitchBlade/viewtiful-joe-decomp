#include "game.h"

typedef struct Scene {
    u8 pad0[0x8C];
    s32 count;
    u8 pad90;
    u8 state;
} Scene;

void fn_8018A744(Scene *scene, s32);
s32 fn_8018AC50(Scene *scene, GameVec3 *target, s32);
void fn_8014A240(Scene *scene);
void fn_8014A418(Scene *scene);
void fn_8014A4E4(Scene *scene);
GameEntity *fn_800F49B4(s32);

void fn_8014A134(Scene *scene)
{
    GameVec3 target = {0.0f, 0.0f, 2152.0f};
    GameEntity *entity;

    switch (scene->state) {
    case 0:
        scene->state++;
        break;
    case 1:
        if (fn_8018AC50(scene, &target, 0) != 0) {
            scene->state = 2;
        } else {
            fn_8014A240(scene);
            fn_8014A418(scene);
            fn_8014A4E4(scene);
        }
        break;
    case 2:
        entity = fn_800F49B4(0x1F);
        if (entity != NULL) {
            entity->position184.x = 0.0f;
        }
        *(u32 *)((u8 *)lbl_803381B0 + 0x11C) |= 0x08000000;
        fn_8018A744(scene, 1);
        scene->count = 0;
        scene->state++;
        break;
    }
}
