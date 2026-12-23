#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Enemy { u8 pad0[0x94]; u8 kind; u8 pad95[0xA88 - 0x95]; } Enemy;

void fn_8019C7CC(void *);

void fn_800F46B0(s32 kind, s32 same)
{
    Enemy *enemy;
    for (enemy = AT(Enemy *, lbl_803381B0, 0x8);
         enemy < AT(Enemy *, lbl_803381B0, 0x8) + AT(u32, lbl_803381B0, 0x3C); enemy++) {
        if (same) {
            if (enemy->kind == kind) fn_8019C7CC(enemy);
        } else {
            if (enemy->kind != kind) fn_8019C7CC(enemy);
        }
    }
}
