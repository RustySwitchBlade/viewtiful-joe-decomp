#include "game.h"

typedef struct Scene {
    u8 pad0[0x8C];
    s32 count;
    u8 pad90;
    u8 state;
} Scene;

extern GameEntity lbl_802C6280;
void fn_8018A344(s32, s32);
void fn_8018A744(Scene *scene, s32);
void fn_80188D90(Scene *scene);
void fn_801442A0(Scene *scene);
void fn_80144318(Scene *scene);
void fn_8014431C(Scene *scene);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_8014419C(Scene *scene)
{
    GameEntity *player = &lbl_802C6280;

    switch (scene->state) {
    case 0:
        fn_8018A344(1, 0);
        player->flags7A8 &= ~1;
        player->angle2EC = 0.0f;
        player->angle194 = 0.0f;
        scene->state++;
        break;
    case 1:
        fn_80188D90(scene);
        break;
    case 2:
        fn_801442A0(scene);
        fn_80144318(scene);
        fn_8014431C(scene);
        break;
    case 3:
        fn_8018A744(scene, 0);
        fn_800FE8C0(player, 1, 0);
        *((u8 *)lbl_803381B0 + 0xC97) = 1;
        *((u8 *)lbl_803381B0 + 0x159) = 1;
        player->flags7A8 |= 1;
        scene->count = 0;
        scene->state++;
        break;
    }
}
