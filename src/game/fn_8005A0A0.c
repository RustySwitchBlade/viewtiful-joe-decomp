#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_8005D564(GameEntity *, int, int);
void fn_800133F8(GameEntity *, int);
int fn_800137E0(GameEntity *, int);
s32 fn_8005B5F8(GameEntity *, int);
s32 fn_8019D630(void);

/* Turns towards lbl_802C6280 while stepping forward, then picks the next state from the distance and value7C4. */
void fn_8005A0A0(GameEntity *entity, f32 distance) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    int direction = (entity->flags98 & 3) << 2;

    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
        entity->transform.rotation.y, dt * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }

    switch (entity->state93) {
    case 0:
        fn_800E348C(entity, 0x7A, direction, 1, 6);
        entity->state93++;
    case 1:
        fn_800E36CC(entity);
        fn_800FE808(entity, 2.0f * dt, entity->transform.rotation.y);
        if (fn_8005B5F8(entity, 0) == 0) {
            if (distance <= entity->value1042 * 120.00001f + 330.0f) {
                fn_800FE8D8(entity, 1, 1, 3, 0);
            }
        }
        if (entity->value7C4 <= 0.0f) {
            fn_800133F8(entity, 0);
        }
        break;
    }
}

/* Turns towards lbl_802C6280 while stepping back from it, then picks the next state from the distance. */
void fn_8005A27C(GameEntity *entity, int flag, f32 distance) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

    entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
        entity->transform.rotation.y, dt * 0.10471976f * 2.0f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }

    switch (entity->state93) {
    case 0:
        fn_800E348C(entity, 0x7B, 0, 1, 2);
        fn_8005D564(entity, 0, 0);
        entity->valueA4 = 90.0f;
        entity->state93++;
    case 1:
        fn_800E36CC(entity);
        if (player->kind90 == 1 && player->state91 == 2) {
            fn_800FE8D8(entity, 1, 1, 3, 0);
            return;
        }
        fn_800FE808(entity, -(dt * 2.0f * 2.0f), entity->transform.rotation.y);
        entity->valueA4 -= dt;
        if (entity->flags174 & 0x20) {
            if (entity->value7C4 <= 0.0f && flag != 0) {
                fn_800133F8(entity, 0);
            } else {
                fn_800FE8C0(entity, 1, 4);
            }
            return;
        }
        if (distance > (entity->value1042 * 100.0f + 400.0f) * 2.0f) {
            fn_800FE8D8(entity, 1, 1, 1, 0);
        } else if (distance < 190.0f) {
            if (player->kind90 == 1 && player->state91 == 0x10) {
                fn_800FE8D8(entity, 1, 1, 8, 0);
                return;
            }
            if (fn_800137E0(entity, 0) != 0) {
                if ((fn_8019D630() & 1) && entity->value7C4 <= 0.0f) {
                    fn_800133F8(entity, 1);
                    return;
                }
                if (entity->state95 != 0) {
                    fn_800FE8D8(entity, 1, 1, 7, 0);
                }
                if (entity->state95 > 1 && (fn_8019D630() & 1)) {
                    fn_800FE8D8(entity, 1, 1, 8, 0);
                }
            }
        } else if (distance >= entity->value1042 * 120.00001f + 330.0f) {
            if (flag != 0) {
                fn_800FE8D8(entity, 1, 1, 3, 0);
            } else if (entity->valueA4 >= 180.0f) {
                fn_800FE8D8(entity, 1, 1, 3, 0);
            }
            if (fn_8005B5F8(entity, 0) != 0) {
                fn_800FE8D8(entity, 1, 1, 6, 0);
            }
        } else if (entity->valueA4 < 0.0f && entity->value1042 == 0 && flag != 0) {
            fn_800133F8(entity, 1);
        }
        break;
    }
}
