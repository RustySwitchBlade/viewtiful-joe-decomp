#include "game.h"

typedef struct Scene {
    u8 pad0[0x90];
    u8 phase;
    u8 state;
    u8 pad92[0xA];
    s16 timer;
    u8 pad9E[0xFA];
    void *light;
} Scene;

extern GameEntity lbl_802C6280;
void fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_800E2A5C(void *);
void fn_800E28FC(u32, s32, s32, s32, s32);

void fn_80188C68(Scene *scene)
{
    GameEntity *player = &lbl_802C6280;

    switch (scene->state) {
    case 0:
        fn_800E348C(player, 2, 0, 1, 5);
        scene->timer = 80;
        scene->state++;
    case 1:
        scene->timer--;
        if (player->angle194 < 1.5707964f) {
            player->position184.z += 4.0f;
        } else {
            player->position184.z -= 4.0f;
        }
        if (scene->timer == 70) {
            fn_800E2A5C(scene->light);
            fn_800E28FC(0x14000000, 0xFF, 0, 60, 0);
        }
        if (scene->timer < 0) {
            scene->phase++;
        }
        break;
    }
}
