#include "game.h"
#include "game_entity.h"

extern GameVec3 lbl_8021E50C[2];
extern GameVec3 lbl_802C62E0;

f32 fn_8003320C(GameVec3* a, GameVec3* b);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
void fn_800B3608(GameEntity* entity);
int fn_800E36CC(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Runs the step state92 selects (0-3) after adding value52484 to valueA4, the timer that steps 1 and 2 wait on.
 * Steps 1 and 3 lower and raise alpha277; step 2 moves the entity to the position in lbl_8021E50C nearer to
 * lbl_802C62E0, or to the other one if that is less than 200 away; step 3 ends with fn_800FE8C0. */
void fn_800B3670(GameEntity* entity) {
    f32 distance0;
    f32 distance1;

    entity->valueA4 += lbl_803381B0->value52484;
    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x8000000E, 0, 1, 6);
        entity->valueA4 = 0.0f;
        entity->flags8C |= 0x14;
        entity->flags8C &= ~0x9700;
        entity->object774->flagsD0 |= 0x1000;
        entity->state7E7 = 1;
        entity->flags7A8 |= 0x30;
        entity->state92++;
        break;
    case 1:
        fn_800E36CC(entity);
        if (entity->alpha277 < 7) {
            entity->alpha277 = 0;
        } else {
            entity->alpha277 -= 7;
        }
        if (entity->valueA4 > 20.0f) {
            fn_800B3608(entity);
            entity->alpha277 = 0;
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        if (entity->valueA4 > 2.0f) {
            distance0 = fn_8003320C(&lbl_802C62E0, &lbl_8021E50C[0]);
            distance1 = fn_8003320C(&lbl_802C62E0, &lbl_8021E50C[1]);
            if (distance0 < distance1) {
                if (distance0 < 200.0f) {
                    entity->index9C = 1;
                } else {
                    entity->index9C = 0;
                }
            } else {
                if (distance1 < 200.0f) {
                    entity->index9C = 0;
                } else {
                    entity->index9C = 1;
                }
            }
            entity->transform.position = lbl_8021E50C[entity->index9C];
            *(GameVec3*)&entity->value25C = entity->transform.position;
            entity->alpha277 = 0;
            entity->state92++;
        }
        break;
    case 3:
        if (entity->alpha277 > 0xF8) {
            entity->alpha277 = 0xFF;
            entity->flags7A8 &= ~0x10;
            entity->flags8C |= 0x9700;
            entity->flags8C &= ~0x10;
            entity->object774->flagsD0 &= ~0x1000;
            fn_800FE8C0(entity, 1, 0x21);
        } else {
            entity->alpha277 += 7;
        }
        break;
    }
}
