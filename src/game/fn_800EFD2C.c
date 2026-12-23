#include "game.h"
#include "game_entity.h"

/* The fields of the game state this function uses. */
typedef struct GameState {
    u8 pad0[0x144];
    u32 flags144;
    u8 pad148[0xA90 - 0x148];
    u32 flagsA90[2];
    u8 padA98[0xC8C - 0xA98];
    u8 stageC8C;
    u8 areaC8D;
    u8 padC8E[0x52484 - 0xC8E];
    f32 frameTime52484;
} GameState;

#define GAME ((GameState *)lbl_803381B0)
#define BIT_SET(array, n) ((array)[(n) >> 5] |= 0x80000000 >> ((n) & 0x1F))

int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* Moves the entity's y up (states 1 and 3, 330.0 above angle7B0) or down (states 2 and 4, to angle7B0), at one of
 * two speeds; a finished downward move can set bit state95 (or state95 + 5) in the game's flagsA90. State 0 waits
 * for bit 0x40000 of flags790. */
void fn_800EFD2C(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 frameTime = GAME->frameTime52484;

    switch (entity->state91) {
    case 0:
        if (entity->flags790 & 0x40000) {
            entity->flags790 &= ~0x40000;
            fn_800FE8C0(entity, entity->kind90, 3);
        }
        break;
    case 1:
        switch (entity->state92) {
        case 0:
            if (entity->transform.position.y >= entity->angle7B0 + 330.0f) {
                fn_800FE8C0(entity, entity->kind90, 0);
                break;
            }
            fn_80129E1C(entity, 0, 4);
            entity->state92++;
            /* fallthrough */
        case 1:
            entity->transform.position.y += frameTime * 4.0f;
            if (entity->transform.position.y > entity->angle7B0 + 330.0f) {
                fn_80129E1C(entity, 1, 4);
                entity->transform.position.y = entity->angle7B0 + 330.0f;
                fn_800FE8C0(entity, entity->kind90, 0);
            }
            break;
        }
        break;
    case 2:
        switch (entity->state92) {
        case 0:
            if (entity->transform.position.y <= entity->angle7B0) {
                fn_800FE8C0(entity, entity->kind90, 0);
                break;
            }
            fn_80129E1C(entity, 2, 4);
            entity->state92++;
            /* fallthrough */
        case 1:
            entity->transform.position.y -= frameTime * 4.0f;
            if (entity->transform.position.y < entity->angle7B0) {
                fn_80129E1C(entity, 3, 4);
                if (GAME->stageC8C == 2 && GAME->areaC8D == 1) {
                    if (GAME->flags144 & 0x08000000) {
                        if (player->value264 < entity->transform.position.z) {
                            BIT_SET(GAME->flagsA90, entity->state95 + 5);
                        }
                    } else if (player->value264 > entity->transform.position.z) {
                        BIT_SET(GAME->flagsA90, entity->state95);
                    }
                } else if (!(entity->state95 & 0x80) && player->value264 > entity->transform.position.z) {
                    BIT_SET(GAME->flagsA90, entity->state95);
                }
                entity->transform.position.y = entity->angle7B0;
                fn_800FE8C0(entity, entity->kind90, 0);
            }
            break;
        }
        break;
    case 3:
        switch (entity->state92) {
        case 0:
            if (entity->transform.position.y >= entity->angle7B0 + 330.0f) {
                fn_800FE8C0(entity, entity->kind90, 0);
                break;
            }
            fn_80129E1C(entity, 0, 4);
            entity->state92++;
            /* fallthrough */
        case 1:
            entity->transform.position.y += frameTime * 12.0f;
            if (entity->transform.position.y > entity->angle7B0 + 330.0f) {
                fn_80129E1C(entity, 1, 4);
                entity->transform.position.y = entity->angle7B0 + 330.0f;
                fn_800FE8C0(entity, entity->kind90, 0);
            }
            break;
        }
        break;
    case 4:
        switch (entity->state92) {
        case 0:
            if (entity->transform.position.y <= entity->angle7B0) {
                fn_800FE8C0(entity, entity->kind90, 0);
                break;
            }
            fn_80129E1C(entity, 2, 4);
            entity->state92++;
            /* fallthrough */
        case 1:
            entity->transform.position.y -= frameTime * 12.0f;
            if (entity->transform.position.y < entity->angle7B0) {
                fn_80129E1C(entity, 3, 4);
                if (GAME->stageC8C == 2 && GAME->areaC8D == 1) {
                    if (GAME->flags144 & 0x08000000) {
                        if (player->value264 < entity->transform.position.z) {
                            BIT_SET(GAME->flagsA90, entity->state95 + 5);
                        }
                    } else if (player->value264 > entity->transform.position.z) {
                        BIT_SET(GAME->flagsA90, entity->state95);
                    }
                } else if (!(entity->state95 & 0x80) && player->value264 > entity->transform.position.z) {
                    BIT_SET(GAME->flagsA90, entity->state95);
                }
                entity->transform.position.y = entity->angle7B0;
                fn_800FE8C0(entity, entity->kind90, 0);
            }
            break;
        }
        break;
    }
}
