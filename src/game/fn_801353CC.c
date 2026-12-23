#include "game.h"

typedef struct Scene {
    u8 pad0[0x91];
    u8 state;
    u8 pad92[0xA];
    u16 timer;
} Scene;

void fn_801354F4(Scene *scene);
void fn_801358C0(Scene *scene);
void fn_8013597C(Scene *scene);
void fn_8018A344(s32, s32);
void fn_8018A744(Scene *scene, s32);
void fn_8009F65C(s32);
void fn_8012A368(s32);
GameEntity *fn_8009F844(s32);
GameEntity *fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);

void fn_801353CC(Scene *scene)
{
    GameEntity *entity = NULL;

    switch (scene->state) {
    case 0:
        fn_8018A344(1, 0);
        lbl_803381B0->flagsA98 |= 0x1000;
        scene->state++;
        fn_8009F65C(1);
        fn_8012A368(13);
        break;
    case 1:
        fn_801354F4(scene);
        fn_801358C0(scene);
        fn_8013597C(scene);
        break;
    case 2:
        scene->timer = 0;
        scene->state++;
        entity = fn_8009F844(0x3F);
        if (entity != NULL) {
            fn_800F47C8(-1.5707964f, -1, 0x40003, 0x74, 0, 1, 0.0f, entity->position184.y,
                        entity->position184.z, 0x202, 0);
        }
        fn_8018A744(scene, 0);
        break;
    case 3:
        fn_801354F4(scene);
        break;
    }
}
