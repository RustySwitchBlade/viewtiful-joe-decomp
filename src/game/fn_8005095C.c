#include "game.h"

f32 fn_80032E28(GameEntity* entity);
int fn_8004D6F4(GameEntity* entity, int a, int b);
void fn_8004EEA4(GameEntity* entity, int a);
void fn_800508F8(GameEntity* entity);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_80129E1C(GameEntity* entity, int sound, int b);

/* Turns the entity to angle2EC, then calls fn_8004D6F4 once valueA4 passes 25. */
void fn_8005095C(GameEntity* entity) {
    GameVec3 position; /* filled in state 0, not read */
    f32 step = lbl_803381B0->value52484;

    entity->value2E8 = 50.0f;
    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 4, 0, 0, 2);
        if (entity->value9DC <= 0.0f) {
            fn_8004EEA4(entity, 1);
            fn_800508F8(entity);
            fn_8004D6F4(entity, 1, 0);
        } else {
            position.x = entity->transform.position.x;
            position.y = entity->transform.position.y + 200.0f;
            position.z = entity->transform.position.z;
            fn_80129E1C(entity, 0xD, 1);
        }
        entity->angle2EC = fn_80032E28(entity);
        entity->state92 = 1;
        entity->valueA4 = 0.0f;
        fn_800E36CC(entity);
        break;
    case 1:
        entity->transform.rotation.y +=
            fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 12.0f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        entity->valueA4 += step;
        fn_800E36CC(entity);
        if (entity->valueA4 > 25.0f) {
            entity->value9E0 = 0.0f;
            entity->value2E8 = 800.0f;
            fn_8004D6F4(entity, 1, 0);
        }
        break;
    }
}
