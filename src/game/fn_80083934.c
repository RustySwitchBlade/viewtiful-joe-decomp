#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_800A1FE0(GameEntity *entity, void *position);
void fn_80129D10(s32, s32);
u8 *fn_800C513C(s32 type, s32 a, void *position);
s32 fn_80129E1C(GameEntity *entity, s32 sound, s32 b);
void fn_8019BF80(s32);
void fn_800A1198(GameEntity *entity);
s32 fn_800A1DF8(GameEntity *entity, s32 handle, s32);

void fn_80083934(GameEntity *entity)
{
    u8 *spark;

    switch (entity->state92) {
    case 0:
        entity->flags7A8 |= 0x10;
        entity->flags8C &= ~0x9000;
        entity->flags8C &= ~4;
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            entity->state93 = 1;
        }
        if (entity->state93) {
            AT(s32, entity, 0xFE0) = fn_800A1FE0(entity, NULL);
            if (AT(s32, entity, 0xFE0) == 0) {
                entity->flags7A8 |= 0x80000000;
            }
            fn_80129D10(0, 0xB3);
            AT(u8, entity, 0x796) = 0;
            entity->valueA4 = 0.0f;
            entity->state92++;
        } else {
            spark = fn_800C513C(0x126, 1, (u8 *)entity + 0x19C);
            if (spark != NULL) {
                AT(u32, spark, 0xD0) |= 0x2000;
                AT(f32, spark, 0x9C) = 0.1f;
            }
            entity->flags8C &= ~0x9000;
            entity->flags7A8 |= 0x80000000;
            fn_80129E1C(entity, 1, 0);
            fn_8019BF80(10);
            fn_800A1198(entity);
        }
        break;
    case 1:
        if (fn_800A1DF8(entity, AT(s32, entity, 0xFE0), 1) != 0) {
            AT(s32, entity, 0xFE0) = 0;
            entity->flags7A8 |= 0x80000000;
        }
        break;
    }
}
