#include "game.h"

/* The fields this function uses of the entity. */
typedef struct TimedEntity {
    u8 pad0[0x84];
    u32 node84;
    u8 pad88[0x94 - 0x88];
    u8 state94;
    u8 state95;
    u8 pad96;
    u8 state97;
    u8 pad98[0x178 - 0x98];
    u32 flags178;
    u8 pad17C[0x7A8 - 0x17C];
    u32 flags7A8;
    u8 pad7AC[0x934 - 0x7AC];
    GameWorldObject *object934;
    GameWorldObject *object938;
    GameWorldObject *object93C;
    u8 pad940[0x98C - 0x940];
    f32 timer98C;
    f32 timer990;
    f32 timer994;
    u8 pad998[0xB6C - 0x998];
    s32 valueB6C;
} TimedEntity;

GameWorldObject *fn_800C503C(s32, s32, u32, s32);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);
s32 fn_80129D10(s32, s32);

/*
 * For an entity in state97 1, or in state97 3 with state94 0x04, 0xB5 or 0xA9: if bit 0x100 of flags178 is clear, sets
 * it, creates up to three objects from node84 and zeroes timer990 and timer994. Zeroes timer98C either way.
 */
void fn_8018DAB8(TimedEntity *entity, s32 unused, s32 which)
{
    s32 kinds[2] = { 0x105, 0x1E8 };
    GameWorldObject *object;

    if (entity->state97 == 1
        || (entity->state94 == 0x04 && entity->state97 == 3)
        || (entity->state94 == 0xB5 && entity->state97 == 3)
        || (entity->state94 == 0xA9 && entity->state97 == 3)) {
        if (!(entity->flags178 & 0x100)) {
            entity->flags178 |= 0x100;
            entity->flags7A8 |= 0x200;
            object = fn_800C503C(kinds[which], 0, entity->node84, 2);
            if (object != NULL) {
                entity->object934 = object;
                fn_800C52FC(object, 0x8000, 0xF8, 12, 0, 1.0f, 4.0f, 0.0f, 0.0f);
            }
            object = fn_800C503C(kinds[which], 0, entity->node84, 11);
            if (object != NULL) {
                entity->object938 = object;
                fn_800C52FC(object, 0x8000, 0xF8, 12, 0, 1.0f, 2.0f, 0.0f, 0.0f);
            }
            object = fn_800C503C(kinds[which], 0, entity->node84, 7);
            if (object != NULL) {
                entity->object93C = object;
                fn_800C52FC(object, 0x8000, 0xF8, 12, 0, 1.0f, 2.0f, 0.0f, 0.0f);
            }
            fn_80129D10(0, 0x70);
            entity->valueB6C = fn_80129D10(0, 0x30);
            entity->timer990 = 0.0f;
            entity->timer994 = 0.0f;
        }
        entity->timer98C = 0.0f;
    }
}
