#include "game.h"
#include "game_entity.h"

void fn_8002DDA0(GameEntity* entity, int a, int b);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
f32 fn_80032CF8(GameEntity* entity);
int fn_800E36CC(void* object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800324C0(GameEntity* entity, int a, int index);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_80031868(GameEntity* entity, f32 value);

/* Turns sideways and fires a volley, turns back and fires again, then returns */
void fn_80030AA0(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    u8 step;

    if (entity->transform.position.y < 550.0f) {
        fn_8002DDA0(entity, 1, 2);
        return;
    }
    step = entity->state92;
    switch (step) {
    case 0:
        fn_800E348C(entity, 9, 0, 0, 4);
        entity->value796 = step;
        entity->angle2EC = fn_80032CF8(entity) > 0.0f ? 1.5707964f : -1.5707964f;
        entity->valueA4 = 0.0f;
        entity->state92 = 1;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if ((entity->valueA4 += frame) >= 96.0f) {
            if (entity->state91 == 0xD) {
                fn_800324C0(entity, 3, 0);
                fn_800324C0(entity, 3, 1);
                fn_800324C0(entity, 3, 2);
            } else if (entity->state91 == 0xF) {
                fn_800324C0(entity, 4, 0);
                fn_800324C0(entity, 4, 1);
                fn_800324C0(entity, 4, 2);
            } else {
                fn_800324C0(entity, 5, 0);
                fn_800324C0(entity, 5, 1);
                fn_800324C0(entity, 5, 2);
                fn_800324C0(entity, 5, 3);
            }
            fn_80129E1C(entity, 0x23, 1);
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            fn_800E348C(entity, 9, 0, 0, 4);
            entity->value796 = 0;
            entity->angle2EC = fn_80032CF8(entity) < 0.0f ? 1.5707964f : -1.5707964f;
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 3:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 2.0f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if ((entity->valueA4 += frame) >= 96.0f) {
            if (entity->state91 == 0xD) {
                fn_800324C0(entity, 3, 0);
                fn_800324C0(entity, 3, 1);
                fn_800324C0(entity, 3, 2);
            } else if (entity->state91 == 0xF) {
                fn_800324C0(entity, 4, 0);
                fn_800324C0(entity, 4, 1);
                fn_800324C0(entity, 4, 2);
            } else {
                fn_800324C0(entity, 5, 0);
                fn_800324C0(entity, 5, 1);
                fn_800324C0(entity, 5, 2);
                fn_800324C0(entity, 5, 3);
            }
            fn_80129E1C(entity, 0x23, 1);
            fn_80031868(entity, 0.0f);
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 4:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            fn_8002DDA0(entity, 1, 0);
        }
        break;
    }
}
