#include "game.h"

int abs(int x);
void fn_800D75D4(s32 a);
void fn_80129D10(s32 a, s32 b);

/* lbl_803381B0's flag words from 0x144. The real length is not known; game.h names other fields before 0xA70. */
typedef struct {
    u8 pad0[0x144];
    u32 bits144[(0xA70 - 0x144) / 4];
} Work;
#define WORK ((Work *)lbl_803381B0)

/* Whether bit n is set; bit 0 is the top bit of the first word. */
static inline u32 test_bit(u32 *bits, u32 n)
{
    bits += n >> 5;
    return *bits & (0x80000000 >> (n & 31));
}

/* Turns the entity to face 0 if the bit state95 selects in bits144 is set and pi if not, updates its flags
   and sets kind90 to 1. */
void fn_800AD15C(GameEntity *entity)
{
    entity->flags8C &= ~0x300;
    entity->flags8C |= 0x10100000;
    if (test_bit(WORK->bits144, entity->state95)) {
        entity->transform.rotation.y = entity->angle194 = 0.0f;
    } else {
        entity->transform.rotation.y = entity->angle194 = 3.1415927f;
    }
    entity->kind90 = 1;
}

/* State handler, stepped by state91. State 0 waits until the bit state95 selects is clear and lbl_802C6280
   is within 99 units in z and y, then records in state95 which side it is on. State 1 turns the entity
   about y, that way round, by an amount that depends on valueA8, until valueA4 has run down to 0. */
void fn_800AD1BC(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;

    switch (entity->state91) {
    case 0:
        if (!test_bit(WORK->bits144, entity->state95)) {
            s32 dz = entity->transform.position.z - player->transform.position.z;
            s32 dy = entity->transform.position.y - player->transform.position.y;

            dz = abs(dz);
            dy = abs(dy);
            if (dz <= 99 && dy <= 99) {
                entity->state91++;
                entity->valueA4 = 900.0f;
                if (entity->transform.position.z > player->transform.position.z) {
                    entity->state95 = 0;
                } else {
                    entity->state95 = 1;
                }
                fn_800D75D4(15);
                fn_80129D10(1, 22);
            }
        }
        break;
    case 1:
        if (entity->state95 == 0) {
            entity->transform.rotation.y += (30.0f - entity->valueA8) * 3.1415927f / 180.0f * step;
        } else if (entity->state95 == 1) {
            entity->transform.rotation.y -= (30.0f - entity->valueA8) * 3.1415927f / 180.0f * step;
        }
        entity->valueA8 += step * 0.51f;
        if (entity->valueA8 >= 30.0f) {
            entity->valueA8 = 19.0f;
        }
        entity->valueA4 -= 30.0f - entity->valueA8 * step;
        if (entity->valueA4 < 0.0f) {
            entity->transform.rotation.y = 0.0f;
            entity->valueA4 = 0.0f;
            entity->state91++;
        }
        break;
    }
}
