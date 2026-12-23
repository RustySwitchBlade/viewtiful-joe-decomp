#include "game.h"
#include "game_entity.h"

/* Data passed to fn_800DD9A0; only the two fields cleared here are named */
typedef struct EntityTable {
    u8 pad0[8];
    f32 value8;
    f32 valueC;
} EntityTable;

extern EntityTable lbl_8021E564;

void fn_8002DBE0(GameEntity* entity, int a, int b);
f32 fn_80032E28(GameEntity* entity);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_800B10A8(GameEntity* entity, int a);
void fn_800B3608(GameEntity* entity);
void fn_800B58B0(void);
void fn_800DD9A0(GameEntity* entity, const void* table);
int fn_800E36CC(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_80129E1C(GameEntity* entity, int sound, int b);

/* Runs the step state92 selects (0-10) after adding value52484 to valueA4, the timer that steps 1, 2, 5 and 7 to 9
 * wait on. Steps 1 and 3 lower and raise alpha277, step 2 moves the entity to (800, 600, 0), step 6 turns it
 * towards angle2EC, steps 5 and 8 call fn_800B10A8 four times while moving value7B4 on, and step 10 ends with
 * fn_800FE8C0. */
void fn_800B3DB8(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    entity->valueA4 += step;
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
        entity->state7E7 = 1;
        entity->value2E8 = 10000.0f;
        entity->flags7A8 |= 0x20;
        fn_8002DBE0(entity, 0, 2);
        fn_800A42C4(entity, 0x80000001, 0, 0, 3);
        fn_80129E1C(entity, 0x15, 0);
        entity->valueA4 = 0.0f;
        entity->state92++;
        break;
    case 5:
        if (entity->valueA4 > 9.0f) {
            *(GameVec3*)&entity->value7AC = lbl_802C6280.transform.position;
            entity->value7AC = -100.0f;
            entity->angle7B0 = 300.0f;
            entity->value7B4 += lbl_803381B0->period * 0.125f;
            fn_800B10A8(entity, 7);
            entity->value7B4 += lbl_803381B0->period * 0.25f;
            fn_800B10A8(entity, 7);
            entity->value7B4 += lbl_803381B0->period * 0.25f;
            fn_800B10A8(entity, 7);
            entity->value7B4 += lbl_803381B0->period * 0.25f;
            fn_800B10A8(entity, 7);
            entity->state92++;
        }
        break;
    case 6:
        entity->angle2EC = fn_80032E28(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC,
                                                    step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            fn_8002DBE0(entity, 0, 0);
            fn_800A42C4(entity, 0x80000002, 0, 0, 3);
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 7:
        fn_800E36CC(entity);
        if (entity->valueA4 > 90.0f) {
            fn_8002DBE0(entity, 2, 0);
            fn_800A42C4(entity, 0x80000003, 0, 0, 3);
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 8:
        fn_800E36CC(entity);
        if (entity->valueA4 > 10.0f) {
            if (entity->state91 == 0x13) {
                fn_800B10A8(entity, 8);
                entity->value7B4 += lbl_803381B0->period * 0.25f;
                fn_800B10A8(entity, 9);
                entity->value7B4 += lbl_803381B0->period * 0.25f;
                fn_800B10A8(entity, 8);
                entity->value7B4 += lbl_803381B0->period * 0.25f;
                fn_800B10A8(entity, 9);
            } else {
                entity->angle7B0 = 0.0f;
                fn_800B10A8(entity, 10);
                entity->value7B4 += lbl_803381B0->period * 0.25f;
                entity->angle7B0 = 400.0f;
                fn_800B10A8(entity, 11);
                entity->value7B4 += lbl_803381B0->period * 0.25f;
                entity->angle7B0 = 200.0f;
                fn_800B10A8(entity, 10);
                entity->value7B4 += lbl_803381B0->period * 0.25f;
                entity->angle7B0 = 600.0f;
                fn_800B10A8(entity, 11);
            }
            fn_80129E1C(entity, 0x3E, 0);
            entity->index9C = 0;
            lbl_8021E564.value8 = 0.0f;
            lbl_8021E564.valueC = 0.0f;
            fn_800DD9A0(entity, &lbl_8021E564);
            entity->state92++;
        }
        break;
    case 9:
        entity->index9C++;
        if (entity->index9C > 0x60) {
            entity->index9C = 0;
            fn_80129E1C(entity, 0x3E, 0);
        }
        fn_800E36CC(entity);
        if (entity->valueA4 > 480.0f || !(entity->mode9B4 & 4)) {
            entity->mode9B4 &= ~4;
            fn_80129E1C(entity, 0x40, 0);
            fn_8002DBE0(entity, 0, 0);
            fn_800A42C4(entity, 0x80000004, 0, 0, 3);
            entity->state92++;
        }
        break;
    case 10:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            fn_800B58B0();
            fn_800FE8C0(entity, 1, 0xF);
        }
        break;
    }
}
