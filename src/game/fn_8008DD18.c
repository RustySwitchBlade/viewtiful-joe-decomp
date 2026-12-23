#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct HitTable {
    u8 data[0x70];
} HitTable;

extern HitTable lbl_8021BE34[];
s32 fn_800A1FE0(GameEntity *entity, void *position);
void *fn_80129D10(s32, s32);
u8 *fn_800C513C(s32 type, s32 a, void *position);
void fn_800DD9A0(GameEntity *entity, HitTable *table);
s32 fn_800A1DF8(GameEntity *entity, s32 handle, s32);

void fn_8008DD18(GameEntity *entity)
{
    u8 *spark;

    if (entity->state91 == 0) {
        switch (entity->state92) {
        case 0:
            if ((lbl_803381B0->flagsAA4 & 0x40000000) && AT(u8, entity, 0x7D2) != 0) {
                entity->state93 = 1;
            }
            if (entity->state93) {
                entity->flags7A8 |= 0x10;
                entity->flags8C &= ~0x9004;
                AT(s32, entity, 0xFE4) = fn_800A1FE0(entity, NULL);
                if (AT(s32, entity, 0xFE4) == 0) {
                    entity->flags7A8 |= 0x80000000;
                }
                fn_80129D10(0, 0xB3);
                AT(u8, entity, 0x796) = 0;
                entity->valueA4 = 0.0f;
            } else {
                fn_80129D10(0, 0x70);
                spark = fn_800C513C(0x126, 1, (u8 *)entity + 0x19C);
                if (spark != NULL) {
                    AT(f32, spark, 0x9C) = 0.4f;
                    AT(f32, spark, 0x98) = 1.2f;
                }
                fn_800DD9A0(entity, lbl_8021BE34);
            }
            entity->state92++;
            break;
        case 1:
            if (!entity->state93) {
                entity->flags7A8 |= 0x80000000;
            } else if (fn_800A1DF8(entity, AT(s32, entity, 0xFE4), 1) != 0) {
                AT(s32, entity, 0xFE4) = 0;
                entity->flags7A8 |= 0x80000000;
            }
            break;
        }
    } else {
        entity->flags7A8 |= 0x80000000;
    }
}
