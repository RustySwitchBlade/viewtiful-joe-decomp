#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

GameEntity *fn_8009F844(s32 kind);
void fn_800FE8C0(GameEntity *entity, s32, s32);
void fn_800F93A4(GameEntity *entity, s32, s32, s32, s32);
void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
u32 fn_8019D630(void);

void fn_80135028(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *target;
    Game *game;

    lbl_803381B0->flagsA78 |= 0x08000000;
    lbl_803381B0->value1BFC = 0.5f;
    lbl_803381B0->value1C00 = 0.5f;
    switch (AT(u8, entity, 0xCE)) {
    case 0:
        entity->index9C = 60;
        AT(u8, entity, 0xCE)++;
        break;
    case 1:
        if (--entity->index9C < 0) {
            target = fn_8009F844(0x1D);
            if (target != NULL) {
                fn_800FE8C0(player, 6, 0);
                fn_800F93A4(player, 0, 0, 1, 5);
                fn_800050EC(0, 0, 1);
                game = lbl_803381B0;
                AT(f32, game, 0x1AF4) = target->vector19C.x + 0.0f;
                AT(f32, game, 0x1AF8) = target->vector19C.y + 200.0f - 200.0f;
                AT(f32, game, 0x1AFC) = target->vector19C.z + 0.0f;
                AT(f32, game, 0x1B00) = 5400.0f;
                AT(f32, game, 0x1B04) = 0.0f;
                AT(f32, game, 0x1B08) = 5450.0f;
                entity->countA0 = 90;
                AT(u8, entity, 0xCE)++;
                entity->state92++;
            }
        }
        break;
    }
}

void fn_8013517C(GameEntity *entity)
{
    if (AT(u8, entity, 0xCD) == 0) {
        AT(u8, entity, 0xCD)++;
    }
}

/* State 1 counts countA0 down; until it runs out, and only while the kind 0x1D entity's state7E7 is 0, that entity is
   shaken around the position it had at the start and its value274 to value276 each go up by 2 per call. */
void fn_80135194(GameEntity *entity)
{
    GameEntity *target;

    switch (entity->state92) {
    case 0:
        break;
    case 1:
        target = fn_8009F844(0x1D);
        if (target != NULL) {
            if (entity->countA0 == 90) {
                entity->positionB4 = target->position184;
                fn_80005378(2, 90, 5.0f);
            }
            if (entity->countA0 < 90 && target->state7E7 == 0) {
                target->flags8C |= 0x10;
                target->value274 += 2;
                target->value275 += 2;
                target->value276 += 2;
                target->position184.x = entity->positionB4.x + (u8)(fn_8019D630() % 20) - 10.0f;
                target->position184.y = entity->positionB4.y + (u8)(fn_8019D630() % 10) - 5.0f;
                target->position184.z = entity->positionB4.z + (u8)(fn_8019D630() % 20) - 10.0f;
            }
        }
        if (--entity->countA0 < 0) {
            entity->state92++;
            entity->state91++;
        }
        break;
    }
}
