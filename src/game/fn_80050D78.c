#include "game.h"

extern const u8 lbl_80217384[];

f32 fn_80032E28(GameEntity* entity);
int fn_8004D6F4(GameEntity* entity, int a, int b);
void fn_800A1B68(GameEntity* entity);
void fn_800DD9A0(GameEntity* entity, const void* table);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
int fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_80129E1C(GameEntity* entity, int sound, int b);

/* Turns the entity towards angle2EC until value9E0 runs out, then moves it with fn_800FE808. */
void fn_80050D78(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800DD9A0(entity, lbl_80217384);
        fn_80129E1C(entity, 4, 0);
        fn_800E348C(entity, 0xE, 0, 0, 0);
        entity->angle2EC = fn_80032E28(entity);
        if (!(entity->flags7A8 & 0x100)) {
            entity->countFB4++;
            if (entity->countFB4 > 2) {
                entity->countFB4 = 0;
                fn_800FE8C0(entity, 1, 4);
                break;
            }
        }
        if (entity->transform.position.z < lbl_802C6280.transform.position.z) {
            entity->transform.rotation.y = 0.0f;
            entity->transform.position.z -= 15.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
            entity->transform.position.z += 15.0f;
        }
        if (entity->value9E0 <= 0.0f) {
            entity->value9E0 = 20.0f;
        }
        entity->state92++;
    case 1:
        entity->transform.rotation.y +=
            fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        entity->value9E0 -= step;
        if (entity->value9E0 <= 0.0f) {
            fn_800FE808(entity, step * -13.0f, entity->angle2EC);
            entity->state830 = 0xFF;
            entity->flags7A8 |= 0x10;
            entity->state92++;
        }
        if (fn_800E36CC(entity) != 0) {
            entity->timer7DC = 0.0f;
            fn_800A1B68(entity);
            entity->state830 = 0;
            entity->flags7A8 &= ~0x100;
            entity->flags7A8 &= ~0x10;
            fn_8004D6F4(entity, 1, 0);
        }
        break;
    case 2:
        entity->transform.rotation.y +=
            fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, step * -19.5f, entity->angle2EC);
        entity->flags7A8 &= ~0x100;
        entity->timer7DC = 0.0f;
        fn_800A1B68(entity);
        entity->state830 = 0;
        entity->flags7A8 &= ~0x10;
        fn_8004D6F4(entity, 1, 0);
        break;
    }
}
