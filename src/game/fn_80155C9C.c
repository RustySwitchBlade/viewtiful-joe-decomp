#include "game.h"

typedef struct Scene {
    u8 pad0[0x90];
    u8 phase;
    u8 pad91[0x47];
    GameEntity *actors[4];
    u8 padE8[0x20];
    GameEntity *actor108;
    GameEntity *actor10C;
    u8 pad110[8];
    GameEntity *actor118;
    GameEntity *actor11C;
    GameEntity *actor120;
} Scene;

GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_8015600C(GameEntity *entity, f32, f32, f32);

/* Creates the nine objects of the scene, stores them in it and sets its phase to 1. */
void fn_80155C9C(Scene *scene)
{
    u16 variants[2][4] = {{2, 2, 1, 4}, {5, 5, 5, 5}};
    s32 set = 0;
    GameEntity *entity;

    if (*(u32 *)((u8 *)lbl_803381B0 + 0x144) & 0x40000000) {
        set = 1;
    }

    entity = fn_800F47C8(-1, 0x40007, 0x3E, variants[set][0] | 0x30, 0xFF, 0.0f, 0.0f, 500.0f, 6000.0f, 0x202, 0);
    scene->actors[0] = entity;
    fn_8015600C(entity, 1.2f, 2.0f, 180.0f);
    entity = fn_800F47C8(-1, 0x40007, 0x3E, variants[set][1] | 0x20, 0xFF, 0.0f, 0.0f, 50.0f, 6400.0f, 0x202, 0);
    scene->actors[1] = entity;
    fn_8015600C(entity, 1.2f, 2.0f, 0.0f);
    entity = fn_800F47C8(-1, 0x40007, 0x3E, variants[set][2] | 0x30, 0xFF, 0.0f, 0.0f, 100.0f, 6855.0f, 0x202, 0);
    scene->actors[2] = entity;
    fn_8015600C(entity, 1.2f, 1.5f, 180.0f);
    entity = fn_800F47C8(-1, 0x40007, 0x3E, variants[set][3] | 0x20, 0xFF, 0.0f, 0.0f, -200.0f, 7320.0f, 0x202, 0);
    scene->actors[3] = entity;
    fn_8015600C(entity, 1.2f, 2.0f, 0.0f);

    scene->actor108 = fn_800F47C8(-1, 0x40007, 0x41, 4, 6, 0.0f, 0.0f, 850.0f, 13800.0f, 0x1000202, 0);
    scene->actor10C = fn_800F47C8(-1, 0x40007, 0x41, 4, 6, 0.0f, 0.0f, 700.0f, 14500.0f, 0x1000202, 0);
    entity = fn_800F47C8(-1, 0x40007, 0x42, 0xD, 0xFF, 0.0f, 0.0f, -600.0f, 7691.0f, 0x202, 0);
    scene->actor118 = entity;
    if (entity != NULL) {
        entity->angle194 = 0.15f;
    }
    scene->actor11C = fn_800F47C8(-1, 0x40007, 0x42, 0xE, 0xFF, 0.0f, 0.0f, 0.0f, 10375.0f, 0x202, 0);
    entity = fn_800F47C8(-1, 0x40007, 0x42, 0xF, 0xFF, 0.0f, -21.0f, 600.0f, 13056.0f, 0x202, 0);
    scene->actor120 = entity;
    if (entity != NULL) {
        entity->angle194 = -0.13f;
    }
    scene->phase = 1;
}
