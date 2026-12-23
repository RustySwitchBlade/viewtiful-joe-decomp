#include "game.h"

typedef struct Scene {
    u8 pad0[0x11C];
    GameEntity *actor11C;
    u8 pad120[0x130 - 0x120];
    GameEntity *previous[2];
    GameEntity *spawned[2];
} Scene;

GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8018B180(s32, s32);

/* Second of the four step functions in the table lbl_80241D08: sets state91 of actor11C by comparing its z with
   lbl_802C6280's, spawns two objects once, and sets a flag on the two that fn_8015607C spawned. */
void fn_80156388(Scene *scene)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = scene->actor11C;
    GameEntity *first = scene->previous[0];
    GameEntity *second = scene->previous[1];
    u32 *bits;

    if (*(u32 *)((u8 *)lbl_803381B0 + 0x144) & 0x20000000) {
        if (player->position184.z < actor->position184.z) {
            actor->state91 = 1;
        }
        if (player->position184.z > actor->position184.z + 50.0f) {
            actor->state91 = 4;
        }
        if (!(lbl_803381B0->flagsA90 & 0x10)) {
            if (*(s8 *)((u8 *)lbl_803381B0 + 0xF1) <= 1) {
                scene->spawned[0] = fn_8009F3C4(-1, 0x4B707, 0x42, 0, 3, 0.0f, 0.0f, 485.0f, 11254.0f, 0x200002, 0, 0);
                scene->spawned[1] = fn_8009F3C4(-1, 0x4B707, 0x42, 0, 3, 0.0f, 0.0f, 723.0f, 12182.0f, 0x200002, 0, 0);
            } else {
                scene->spawned[0] = fn_8009F3C4(-1, 0x4B707, 0x42, 0, 3, 0.0f, 0.0f, 485.0f, 11254.0f, 0x200002, 1, 0);
                scene->spawned[1] = fn_8009F3C4(-1, 0x4B707, 0x42, 0, 3, 0.0f, 0.0f, 723.0f, 12182.0f, 0x200002, 1, 0);
            }
            lbl_803381B0->flagsA90 |= 0x10;
        }
    }
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xC58) & 0x20000000) {
        if (first != NULL && first->state94 == 0x42 && (first->flags8C & 1)) {
            first->flags8C |= 0x20000;
        }
        if (second != NULL && second->state94 == 0x42 && (second->flags8C & 1)) {
            second->flags8C |= 0x20000;
        }
    }

    bits = &lbl_803381B0->flagsA90;
    if (*(u32 *)((u8 *)bits + ((actor->state95 >> 5) << 2)) & (0x80000000 >> (actor->state95 & 31))) {
        fn_8018B180(7, 1);
    }
}
