#include "game.h"
#include "game_entity.h"

extern u8 lbl_80214F0C[];
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity* entity);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
int fn_80129E1C(GameEntity* entity, int sound, int b);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
f32 fn_800E9F74(f32 value, int mode);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800A26D0(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_80023370(GameEntity* entity, int a);

/* Sliding charge: decelerating dash, rising with two type-0x203 effects, then recovery */
void fn_8001FDBC(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    GameWorldObject* object;

    switch (step) {
    case 0:
        fn_800E348C(entity, 8, 0, 0x11, 0);
        entity->flags7A8 |= 0x10;
        entity->state830 = 0xFF;
        entity->value7D7 = step;
        entity->transform.rotation.x = 0.0f;
        entity->flags8C &= ~0x8000;
        entity->valueA8 = 11.0f;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        fn_800FE808(entity, entity->valueA8 * frame, entity->transform.rotation.y);
        if ((entity->valueA8 -= frame * 0.05f) < 0.0f) {
            entity->valueA8 = 0.0f;
        }
        break;
    case 2:
        fn_80129E1C(entity, 3, 1);
        fn_800E348C(entity, 9, 0, 0x11, 1);
        object = fn_800C503C(0x203, 0, entity->value84, 1);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->valueD4 = 0xFFFF;
            object->position90.z = 2.2f;
            object->value228 = 40.0f;
        }
        entity->valueA4 = 30.0f;
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        entity->transform.position.y += frame * 12.0f;
        fn_800FE808(entity, entity->valueA8 * frame, entity->transform.rotation.y);
        if ((entity->valueA8 -= frame * 0.05f) < 0.0f) {
            entity->valueA8 = 0.0f;
        }
        if ((entity->valueA4 = fn_800E9F74(entity->valueA4 - frame, 2)) <= 0.0f) {
            object = fn_800C503C(0x203, 0, entity->value84, 1);
            if (object != NULL) {
                object->flags10C = 0x01040100;
                object->valueD4 = 0xFFFF;
                object->position90.z = 2.2f;
                object->valueC4 = 0.9f;
            }
            entity->state92++;
        }
        fn_800DD9A0(entity, lbl_80214F0C);
        break;
    case 4:
        fn_800E348C(entity, 0xA, 0, 0x11, 1);
        if (entity->state1041 == 1) {
            fn_800A26D0(entity);
        }
        entity->flags8C |= 0x8000;
        entity->state92++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            entity->flags7A8 &= ~0x10;
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
    fn_80023370(entity, 1);
}
