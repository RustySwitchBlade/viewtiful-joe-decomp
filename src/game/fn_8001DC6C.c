#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity* entity);
/* Floats first: this parameter order reproduces the original argument setup. */
GameEntity* fn_8009F3C4(f32 rot, f32 x, f32 y, f32 z, int a, int type, int b, int c, int d, int e, u8 f, u8 group);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_80005378(int a, int b, f32 c);

/* Ground slam: fall until landing, then four type-0x128 shock effects and a camera shake */
void fn_8001DC6C(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    GameWorldObject* object;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 4, 0, 0, 4);
        entity->state7E7 = 1;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            entity->state92++;
            break;
        }
        entity->value7EC += step * 1.1999999f;
        break;
    case 2:
        fn_800E348C(entity, 5, 0, 0, 4);
        fn_8009F3C4(0.0f, entity->transform.position.x, entity->transform.position.y, entity->transform.position.z,
                    -1, 0x162007, 0xBD, 0, 0xFF, 2, entity->value831, entity->group794);
        object = fn_800C503C(0x128, 1, entity->value84, 0xD);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        object = fn_800C503C(0x128, 1, entity->value84, 0xD);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = 1.5f;
            object->flagsD0 |= 4;
            object->vector58.y = -0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        object = fn_800C503C(0x128, 1, entity->value84, 0x10);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = 1.5f;
            object->vector58.y = 0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        object = fn_800C503C(0x128, 1, entity->value84, 0x10);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->position90.z = 1.5f;
            object->flagsD0 |= 4;
            object->vector58.y = -0.5f;
            object->value9C = 0.04f;
            object->valueD4 = 50;
        }
        fn_80129E1C(entity, 0x14, 1);
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            if (entity->flag7D0 == 0) {
                fn_800FE8C0(entity, 1, 0xB);
            } else {
                fn_800FE8C0(entity, 1, 0);
            }
        }
        if ((entity->valueA4 += step) == 8.0f) {
            fn_80005378(1, 0xA, 8.0f);
        }
        break;
    }
}
