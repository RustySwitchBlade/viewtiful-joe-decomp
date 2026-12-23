#include "game.h"

#define FABS(x) ((x) < 0.0f ? -(x) : (x))

extern const u8 lbl_80217384[];

f32 fn_80032E28(GameEntity* entity);
int fn_8004E3F4(GameEntity* entity);
void fn_800DD9A0(GameEntity* entity, const void* table);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);

/* Turns the entity to angle2EC and moves it, then calls fn_8004E3F4 by distance and valueA4. */
void fn_8004F084(GameEntity* entity) {
    f32 distance = FABS(entity->transform.position.z - lbl_802C6280.transform.position.z);
    f32 step = lbl_803381B0->value52484;

    entity->valueA4 += step;
    switch (entity->state92) {
    case 0:
    default:
        fn_800DD9A0(entity, lbl_80217384);
        fn_800E348C(entity, 1, 0, 1, 2);
        entity->angle2EC = fn_80032E28(entity);
        entity->valueA4 = 0.0f;
        entity->index9C = 0;
        entity->state92 = 1;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y +=
            fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, step * 5.0f, entity->transform.rotation.y);
        if (entity->mode9B4 == 2) {
            if (FABS(distance) < 150.0f) {
                fn_8004E3F4(entity);
            } else if (entity->valueA4 > 120.0f) {
                fn_8004E3F4(entity);
            }
        } else {
            if (FABS(distance) < 150.0f) {
                fn_8004E3F4(entity);
            } else if (entity->valueA4 > 180.0f) {
                fn_8004E3F4(entity);
            }
        }
        break;
    }
}
