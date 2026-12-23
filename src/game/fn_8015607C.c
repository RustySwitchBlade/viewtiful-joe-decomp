#include "game.h"

/* The one field of the four actors read here; GameEntity has no name for it. */
typedef struct Actor {
    u8 pad0[0x808];
    GameEntity *entity808;
} Actor;

typedef struct Scene {
    u8 pad0[0xD4];
    u32 flagsD4;
    Actor *actors[4];
    u8 padE8[0x118 - 0xE8];
    GameEntity *actor118;
    u8 pad11C[0x130 - 0x11C];
    GameEntity *spawned[2];
} Scene;

GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
s32 fn_80156708(GameEntity *, GameEntity *, s32);
void fn_8018B180(s32, s32);

/* One of the four step functions of the scene fn_80155C9C sets up: handles the actor pairs 0/1 and 2/3, then actor118. */
void fn_8015607C(Scene *scene)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *first = scene->actors[0]->entity808;
    GameEntity *second = scene->actors[1]->entity808;
    GameEntity *third = scene->actors[2]->entity808;
    GameEntity *fourth = scene->actors[3]->entity808;
    GameEntity *actor = scene->actor118;
    u32 *bits;

    if (!(lbl_803381B0->flagsA90 & 0x20000000)) {
        fn_80156708(first, second, 2);
    } else if (!(scene->flagsD4 & 0x80000000)) {
        scene->flagsD4 |= 0x80000000;
        fn_8009F3C4(-1, 0x6B707, 0x38, 0, 0xFF, 0.0f, 0.0f, -230.0f, 6190.0f, 0x202, 7, 0);
    }
    if (!(lbl_803381B0->flagsA90 & 0x10000000)) {
        fn_80156708(third, fourth, 3);
    } else if (!(scene->flagsD4 & 0x40000000)) {
        scene->flagsD4 |= 0x40000000;
        fn_8009F3C4(-1, 0x6B707, 0x38, 0, 0xFF, 0.0f, 0.0f, -470.0f, 7080.0f, 0x202, 5, 0);
    }

    if (*(u32 *)((u8 *)lbl_803381B0 + 0x144) & 0x40000000) {
        if (player->position184.z < actor->position184.z) {
            actor->state91 = 1;
        }
        if (player->position184.z > actor->position184.z + 50.0f) {
            actor->state91 = 4;
        }
        if (!(lbl_803381B0->flagsA90 & 0x20)) {
            if (*(s8 *)((u8 *)lbl_803381B0 + 0xF1) <= 1) {
                scene->spawned[0] = fn_8009F3C4(-1, 0x4B707, 0x42, 0, 2, 0.0f, 0.0f, 0.0f, 8500.0f, 0x200002, 0, 0);
                scene->spawned[1] = fn_8009F3C4(-1, 0x4B707, 0x42, 0, 2, 0.0f, 0.0f, 230.0f, 9820.0f, 0x200002, 0, 0);
            } else {
                scene->spawned[0] = fn_8009F3C4(-1, 0x4B707, 0x42, 0, 2, 0.0f, 0.0f, 0.0f, 8500.0f, 0x200002, 1, 0);
                scene->spawned[1] = fn_8009F3C4(-1, 0x4B707, 0x42, 0, 2, 0.0f, 0.0f, 230.0f, 9820.0f, 0x200002, 1, 0);
            }
            lbl_803381B0->flagsA90 |= 0x20;
        }
    }

    bits = &lbl_803381B0->flagsA90;
    if (*(u32 *)((u8 *)bits + ((actor->state95 >> 5) << 2)) & (0x80000000 >> (actor->state95 & 31))) {
        fn_8018B180(3, 1);
    }
}
