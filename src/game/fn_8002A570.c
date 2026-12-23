#include "game.h"
#include "game_entity.h"

void fn_800067D0(int group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 GameVec3* b, GameVec3* c, int d);
f32 fn_800E91BC(const GameVec3* a, const GameVec3* b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_8002DBE0(GameEntity* entity, int a, int b);
int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
f32 fn_80032DE0(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
GameEntity* fn_8002D67C(GameEntity* entity, s8 mode, int index);

/* Turns toward the Game focus point and fires a volley of shots */
void fn_8002A570(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    GameVec3 a;
    GameVec3 b;
    GameWorldObject* object;
    f32 angle;

    fn_800067D0((s8)entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &a, &b, 0);
    angle = fn_800E91BC(&a, &lbl_803381B0->position19E8);
    entity->transform.rotation.y += fn_800E93E8(b.y, angle, step * 0.41887903f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    entity->valueA4 += step;
    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 0x16, 0);
        fn_8002DBE0(entity, 0, 2);
        fn_800A42C4(entity, 0x2C, 0, 0, 3);
        entity->index9C = 5;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            object = fn_800C503C(0x12F, 1, entity->value84, 2);
            if (object != NULL) {
                object->flagsD0 |= 0x2000;
                object->position90.z = 0.2f;
                object->value10B = 2;
                object->value238 = 40.0f;
                object->value88 = 87.890625f;
                object->value9C = 0.06f;
                object->valueD4 = -1;
            }
            entity->timer9D4 = 0.0f;
            entity->state92++;
            entity->valueA4 = 25.0f;
        }
        break;
    case 2:
        fn_800E36CC(entity);
        if (fn_80032DE0(entity) < 600.0f || entity->index9C <= 0) {
            fn_800FE8C0(entity, 1, 0x10);
            break;
        }
        if (entity->valueA4 > 50.0f) {
            fn_80129E1C(entity, 0x2F, 0);
            fn_8002D67C(entity, 9, 0);
            entity->valueA4 = 0.0f;
            entity->index9C--;
        }
        break;
    }
}
