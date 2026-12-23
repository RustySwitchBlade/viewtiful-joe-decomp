#include "game.h"

void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Two steps selected by state92. The first calls fn_800F93A4 for the player with arguments that depend on
   whether its referenceY equals its position184.y; the second adds 0.8 to the player's value7EC and, when the
   two are equal, calls it again and moves the entity on to its next state91. */
void fn_80188D90(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;

    switch (entity->state92) {
    case 0:
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 0, 0xA);
        } else {
            fn_800F93A4(player, 0x82, 0, 1, 0xF);
        }
        entity->state92++;
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y) {
            fn_800F93A4(player, 0x82, 0, 1, 5);
            fn_800FE8C0(entity, entity->kind90, ++entity->state91);
        }
        break;
    }
}

/* A constant no code refers to, between this function's pool and fn_80188E78's; probably the pool of a function
   the original linker stripped. */
const f32 lbl_8020CCA4 __attribute__((section(".rodata"))) = 0.8f;
