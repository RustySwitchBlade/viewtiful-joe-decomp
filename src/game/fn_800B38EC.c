#include "game.h"
#include "game_entity.h"

extern GameVec3 lbl_8021DB0C[4];

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_800B10A8(GameEntity* entity, int a);
void fn_800B3608(GameEntity* entity);
int fn_800E36CC(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_80129E1C(GameEntity* entity, int sound, int b);

/* Runs the step state92 selects (0-7) after adding value52484 to valueA4, the timer that steps 1, 2 and 7 wait on.
 * Steps 1 and 3 lower and raise alpha277, step 2 moves the entity to (800, 600, 0), step 6 calls fn_800B10A8 once for
 * each position in lbl_8021DB0C, and step 7 ends with fn_800FE8C0. */
void fn_800B38EC(GameEntity* entity) {
    u32 i;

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
            entity->flags7A8 &= ~1;
            entity->transform.position.x = 800.0f;
            entity->transform.position.y = 600.0f;
            entity->transform.position.z = 0.0f;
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
            entity->state92++;
        } else {
            entity->alpha277 += 7;
        }
        break;
    case 4:
        entity->value2E8 = 10000.0f;
        entity->state7E7 = 1;
        entity->flags7A8 |= 0x20;
        fn_800A42C4(entity, 0x8000000A, 0, 0, 3);
        fn_80129E1C(entity, 0x22, 0);
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 5:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            entity->index9C = 0;
            entity->state92++;
        }
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            *(GameVec3*)&entity->value7AC = lbl_8021DB0C[i];
            fn_800B10A8(entity, 7);
        }
        entity->mode9B4 |= 8;
        fn_80129E1C(entity, 0x3A, 0);
        entity->state92++;
        break;
    case 7:
        if (entity->valueA4 > 60.0f) {
            entity->mode9B4 &= ~4;
            fn_800FE8C0(entity, 1, 0x18);
        }
        break;
    }
}
