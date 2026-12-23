#include "game.h"

typedef struct Scene {
    u8 pad0[0x120];
    GameEntity *boss;
    u8 pad124[0x14];
    GameEntity *left;
    GameEntity *right;
} Scene;

extern GameEntity lbl_802C6280;
void fn_8018B180(s32, s32);

void fn_801565F4(Scene *scene)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *left;
    GameEntity *boss;
    GameEntity *right;
    u32 *bits;

    boss = scene->boss;
    left = scene->left;
    right = scene->right;

    if (*(u32 *)((u8 *)lbl_803381B0 + 0x144) & 0x10000000) {
        if (player->position184.z < boss->position184.z) {
            boss->state91 = 1;
        }
        if (player->position184.z > boss->position184.z + 50.0f) {
            boss->state91 = 4;
        }
    }
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xC58) & 0x10000000) {
        if (left != NULL && left->state94 == 0x42 && (left->flags8C & 1)) {
            left->flags8C |= 0x20000;
        }
        if (right != NULL && right->state94 == 0x42 && (right->flags8C & 1)) {
            right->flags8C |= 0x20000;
        }
    }
    bits = &lbl_803381B0->flagsA90;
    if (*(u32 *)((u8 *)bits + ((boss->state95 >> 5) << 2)) & (0x80000000 >> (boss->state95 & 31))) {
        fn_8018B180(15, 1);
    }
}
