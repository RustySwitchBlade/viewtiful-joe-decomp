#include "game.h"

typedef struct {
    u8 data[0x38];
} Entry38;

extern f32 lbl_80338114;
extern Entry38 lbl_8021896C[];
extern void (*lbl_802189A4[])(GameEntity *entity);

void fn_800A28EC(GameEntity *entity, s32);
void fn_800A3E60(GameEntity *entity, Entry38 *table, s32 count);
void fn_800A3EB0(GameEntity *entity);
void fn_800A402C(GameEntity *entity);
void fn_800DD4C4(GameEntity *entity);

/*
 * Copies value52484 to lbl_80338114 and, while mode15B is 0, calls the lbl_802189A4 handler for kind90. With the top
 * bit of flags7A8 set it releases the entity; fn_800A3E60 is called only within 1000 of the player in z.
 */
void fn_80069AC8(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    f32 distance;

    lbl_80338114 = lbl_803381B0->value52484;
    if (lbl_803381B0->value52430 == 0) {
        entity->mode15B = 0;
    }
    if (entity->mode15B == 0) {
        lbl_802189A4[entity->kind90](entity);
    } else if (entity->mode15B == 2) {
        fn_800A28EC(entity, 0);
    }
    if (entity->flags7A8 & 0x80000000) {
        fn_800A402C(entity);
    } else {
        distance = entity->transform.position.z - player->transform.position.z;
        if ((distance < 0.0f ? -distance : distance) < 1000.0f) {
            fn_800A3E60(entity, lbl_8021896C, 1);
        }
        fn_800A3EB0(entity);
        fn_800DD4C4(entity);
    }
}
