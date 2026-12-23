#include "game.h"

void fn_800F93A4(GameEntity *, s32, s32, s32, s32);

typedef struct Scene {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xA];
    s16 timer9C;
    u8 pad9E[0x30];
    u8 stepCE;
} Scene;

typedef struct GameView1C00 {
    u8 pad0[0x1C00];
    f32 value1C00;
} GameView1C00;

void fn_80134C38(Scene *scene) {
    GameEntity *player = &lbl_802C6280;

    switch (scene->stepCE) {
    case 0:
        ((GameView1C00 *)lbl_803381B0)->value1C00 = 0.2f;
        lbl_803381B0->flagsA78 |= 0x08000000;
        player->position184.z = 50.0f;
        player->flags8C &= ~0x1000;
        fn_800F93A4(player, 2, 0, 1, 5);
        scene->stepCE++;
        break;
    case 1:
        player->position184.z += 4.5f;
        scene->timer9C--;
        if (player->position184.z > 800.0f || scene->timer9C < 0) {
            scene->stepCE++;
            scene->state91++;
        }
        break;
    }
}
