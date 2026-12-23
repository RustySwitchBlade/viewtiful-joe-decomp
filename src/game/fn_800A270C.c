#include "game.h"

/* The object an entity's hit list points to. */
typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
} HitSource;

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource *listC0[16];
    s16 count100;
    s16 count102;      /* entries in listC0 */
} HitInfo;

/* The entity fields used here; game_entity.h does not name all of them. */
typedef struct HitEntity {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 pad92[0x5E8 - 0x92];
    HitInfo hit5E8;
    u8 pad6EC[0x7A8 - 0x6EC];
    u32 flags7A8;
    u8 pad7AC[0xFA8 - 0x7AC];
    struct HitEntity *targetFA8;
    s16 valueFAC;
    u8 padFAE[0x1054 - 0xFAE];
    u16 value1054;
    u16 value1056;
    u16 percent1058;
    u8 pad105A[0x28FE - 0x105A];
    u8 count28FE;      /* player only */
} HitEntity;

s32 fn_800A28B8(s32);

/* If the entity's hit list is not empty: takes percent1058 percent of amount, passes it through fn_800A28B8,
   scales it by game settings, the entity's flags and state and the listed objects' flags, subtracts the result
   from valueFAC and adds it to value1056 and value1054. When the entity is the player's targetFA8, also sets the
   player's count28FE to 10. */
void fn_800A270C(HitEntity *entity, s32 amount)
{
    HitInfo *hit = &entity->hit5E8;
    HitEntity *player = (HitEntity *)&lbl_802C6280;
    s32 value;
    s32 factor;
    u32 i;

    if (hit->count102 != 0) {
        value = fn_800A28B8(entity->percent1058 * amount / 100);
        if (lbl_803381B0->resetArea[0x160 - 0xE0] == 6) {
            value -= value / 4;
        }
        if (lbl_803381B0->value5244E > 1) {
            value += value / 2;
        }
        if (entity->flags7A8 & 0x100) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                value *= 3;
            } else {
                value *= 2;
            }
        } else if (lbl_803381B0->value5245A != 0) {
            factor = 1;
            for (i = 0; i < hit->count102; i++) {
                if (hit->listC0[i]->flags38 & 0x10) {
                    factor = 3;
                }
                if (hit->listC0[i]->flags38 & 0x20) {
                    factor = 3;
                }
            }
            value *= factor;
        }
        if (entity->kind90 == 2 && (entity->state91 == 4 || entity->state91 == 6 || entity->state91 == 5)) {
            value *= 2;
        }
        entity->valueFAC -= value;
        entity->value1056 += value;
        entity->value1054 += value;
        if (player->targetFA8 == entity) {
            player->count28FE = 10;
        }
    }
}
