#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

u8 *fn_8009F844(s32 kind);
GameEntity *fn_8019D610(u32 id, s32);
void fn_800050EC(s32, s32, s32);
f32 fn_800E91BC(const GameVec3 *a, const GameVec3 *b);

void fn_801956FC(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    GameRecord2C *record = lbl_803381B0->records18;
    u8 *boss;
    GameEntity *target;
    GameVec3 pos;
    f32 dz;
    Game *game;

    if (AT(u8, entity, 0xCE) == 0) {
        boss = fn_8009F844(0);
        if (boss != NULL) {
            dz = AT(f32, player, 0x18C) - AT(f32, boss, 0x18C);
            lbl_803381B0->flagsA78 |= 0x08000000;
            lbl_803381B0->value1BFC = 0.5f;
            lbl_803381B0->value1C00 = 0.5f;
            target = fn_8019D610(player->value84, 1);
            pos = *(GameVec3 *)((u8 *)target + 0xA0);
            game = lbl_803381B0;
            AT(GameVec3, game, 0x1AF4) = pos;
            AT(GameVec3, game, 0x1B00) = pos;
            dz *= 0.25f;
            AT(f32, game, 0x1AFC) = pos.z - dz;
            AT(f32, game, 0x1B08) = pos.z - dz;
            fn_800050EC(0, 0, 1);
            if (AT(u8, entity, 0xCD) > 1) {
                AT(u8, entity, 0xCE)++;
            }
        }
    }
    record->value18 = fn_800E91BC(&lbl_803381B0->position1AB8, &lbl_803381B0->position19E8);
}
