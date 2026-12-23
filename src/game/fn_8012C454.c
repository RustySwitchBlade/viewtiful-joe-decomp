#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8009F65C(s32 all);
void fn_8018A344(s32, s32);
void fn_8018A744(GameEntity *entity, s32);
void fn_8012C604(GameEntity *entity);
void fn_8012C584(GameEntity *entity);

void fn_8012C454(GameEntity *entity)
{
    Game *game = lbl_803381B0;
    u8 *area = (u8 *)game + 0xB00;
    GameEntity *player = &lbl_802C6280;

    switch (entity->state91) {
    case 0:
        if (AT(s32, area, 0x8C) != 0 && (AT(u32, game, 0x144) & 0x01000000)) {
            entity->state91++;
            fn_8009F65C(1);
        }
        break;
    case 1:
        if (AT(s32, area, 0x8C) == 0) {
            fn_8018A344(1, 0);
            player->flags7A8 &= ~1;
            entity->state91++;
        }
        break;
    case 2:
        fn_8012C604(entity);
        fn_8012C584(entity);
        if (AT(u32, lbl_803381B0, 0x114) & 0x4000) {
            entity->state91++;
        }
        break;
    case 3:
        player->flags7A8 |= 1;
        fn_8018A744(entity, 0);
        AT(u8, lbl_803381B0, 0xC97) = 1;
        AT(u8, lbl_803381B0, 0x159) = AT(u8, lbl_803381B0, 0xC8D) + 1;
        AT(u8, lbl_803381B0, 0x158) = 0;
        entity->state91++;
        break;
    }
}
