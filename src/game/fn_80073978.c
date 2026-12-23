#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct HitTable {
    u8 data[0x70];
} HitTable;

extern HitTable lbl_80219A84[];
void fn_800FE8C0(GameEntity *entity, s32, s32);
GameEntity *fn_8009F8A4(s32 kind, s32 side);
void fn_80073B94(GameEntity *entity);
void fn_80073CA8(GameEntity *entity);
void fn_800DD9A0(GameEntity *entity, HitTable *table);

void fn_80073978(GameEntity *entity)
{
    GameEntity *partner = AT(GameEntity *, entity, 0x1060);
    GameEntity *other;

    switch (entity->state91) {
    case 0:
        if (AT(u32, entity, 0x790) & 0x40000) {
            switch (entity->state92) {
            case 0:
                if (entity->state94 == 0x30) {
                    if (partner != NULL) {
                        AT(u32, partner, 0x804) |= 0x80000000;
                        entity->state92++;
                    }
                } else if (entity->state94 == 0x31) {
                    fn_800FE8C0(entity, 1, 2);
                }
                break;
            case 1:
                if (AT(u32, partner, 0x804) & 0x40000000) {
                    entity->state92++;
                }
                break;
            case 2:
                if (entity->state94 == 0x30) {
                    fn_800FE8C0(entity, 1, 1);
                    other = fn_8009F8A4(0x31, entity->state95);
                    if (other != NULL) {
                        AT(u32, other, 0x790) |= 0x40000;
                    }
                }
                break;
            }
        }
        break;
    case 1:
        fn_80073B94(entity);
        break;
    case 2:
        fn_80073CA8(entity);
        break;
    case 3:
        if (!(entity->flags7A8 & 0x10)) {
            fn_800DD9A0(entity, lbl_80219A84);
        }
        break;
    }
}
