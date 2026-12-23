#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

extern u8 lbl_8021579C[];
int fn_80032F30(GameEntity* entity);
int fn_800A42C4(GameEntity* entity, int a, int b, int c, int d);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
void fn_800DD9A0(GameEntity* entity, const void* table);
int fn_800E36CC(GameEntity* entity);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void* fn_80129D10(int a, int b);

/* Jump attack: turn, leap, spawn a type-0x128 effect after 3 frames, land */
void fn_8002BA18(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    GameWorldObject* object;

    switch (entity->state92) {
    case 0:
        if (fn_80032F30(entity) != 0) {
            entity->angle2EC = ABS(entity->transform.rotation.y) < 1.5707964f ? 0.0f : 3.1415927f;
        } else {
            entity->angle2EC = ABS(entity->transform.rotation.y) < 1.5707964f ? 3.1415927f : 0.0f;
        }
        entity->transform.rotation.y = entity->angle2EC;
        fn_80129D10(0, 0x4D);
        fn_800A42C4(entity, 0x21, 0, 0x10, 3);
        entity->value796 = 0;
        entity->transform.position.y += 5.0f;
        entity->state92++;
    case 1:
        entity->value7EC = step * 1.8f;
        if (fn_800E36CC(entity) != 0) {
            fn_80129D10(0, 0x28);
            entity->state92++;
        }
        break;
    case 2:
        fn_800A42C4(entity, 0x22, 0, 0x10, 1);
        entity->valueA8 = 0.0f;
        entity->state92++;
    case 3:
        if ((entity->valueA8 += step) >= 3.0f) {
            if (!(entity->flags174 & 0x80)) {
                object = fn_800C503C(0x128, 1, entity->value84, 0x13);
                if (object != NULL) {
                    object->flagsD0 |= 0x2000;
                    if (entity->angle2EC == 3.1415927f) {
                        object->flagsD0 |= 0x4;
                    }
                    object->position90.z = 0.6f;
                    object->vector58.y = 1.5f;
                    object->value9C = 0.04f;
                }
            }
            entity->valueA8 = 0.0f;
        }
        if (entity->value796 == 0) {
            fn_800DD9A0(entity, lbl_8021579C);
        }
        fn_800FE808(entity, step * 20.0f, entity->transform.rotation.y);
        entity->value7EC = step * 1.8f;
        if (fn_800E36CC(entity) != 0) {
            entity->state92 = 4;
        }
        break;
    case 4:
        fn_800A42C4(entity, 0x23, 0, 0x10, 2);
        entity->state92++;
    case 5:
        entity->value7EC += step * 0.7f;
        if (fn_800E36CC(entity) != 0) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
