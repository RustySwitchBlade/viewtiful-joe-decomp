#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity *, int, int, int, int);
int fn_800E36CC(GameEntity *);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800EA618(void *, GameEntity *, int);
void *fn_800F47C8(int, int, int, int, int, f32, f32, f32, f32, int, u8);
void fn_800FE8C0(GameEntity *, int, int);
void fn_800FE8D8(GameEntity *, int, int, int, int);
void fn_8005D564(GameEntity *, int, int);
void fn_800133F8(GameEntity *, int);
int fn_800137E0(GameEntity *, int);
s32 fn_8005B5F8(GameEntity *, int);
s32 fn_8019D630(void);

/* Turns towards lbl_802C6280, steps the six-part state93 sequence, then picks the next state from the distance. */
void fn_8005A660(GameEntity *entity, int flag, f32 distance) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    GameEntity *effect;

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
        fn_800E348C(entity, 0x77, 0, 1, 3);
        fn_8005D564(entity, 1, 0);
        effect = fn_800F47C8(-1, 7, 0x97, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, entity->group794);
        if (effect != NULL) {
            fn_800EA618(&effect->unk250, entity, -1);
        }
        entity->valueA4 = 138.0f;
        entity->state93++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state93++;
        }
        break;
    case 2:
        fn_800E348C(entity, 0x78, 0, 1, 0);
        fn_8005D564(entity, 1, 1);
        entity->state93++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            entity->state93++;
        }
        break;
    case 4:
        fn_800E348C(entity, 0x79, 0, 1, 0);
        fn_8005D564(entity, 1, 0);
        entity->valueA8 = 0.0f;
        entity->state93++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            entity->state93 = 0;
        }
        break;
    }

    if (player->kind90 == 1 && player->state91 == 2) {
        return;
    }
    if (entity->flags174 & 0x20) {
        if (flag != 0 && entity->value7C4 <= 0.0f) {
            fn_800133F8(entity, 0);
        } else if (fn_8019D630() & 1) {
            fn_800FE8C0(entity, 1, 0x17);
        } else {
            fn_800FE8C0(entity, 1, 4);
        }
        return;
    }
    if (distance > entity->value1042 * 100.0f + 400.0f + 80.0f) {
        entity->valueA4 -= dt;
        if (entity->valueA4 <= 0.0f) {
            fn_800FE8D8(entity, 1, 1, 1, 0);
        }
    } else if (distance < 190.0f) {
        if (fn_8005B5F8(entity, 0) != 0) {
            return;
        }
        if (flag != 0 && distance < 90.0f) {
            fn_800FE8C0(entity, 1, 0x21);
            return;
        }
        if (entity->value7C4 <= 0.0f) {
            if (entity->value7DA <= 2) {
                if (flag != 0) {
                    fn_800FE8C0(entity, 1, 0x21);
                    return;
                }
            } else {
                entity->value7DA = 0;
                fn_800FE8C0(entity, 1, 0x22);
            }
        }
        if (fn_800137E0(entity, 0) != 0) {
            if (entity->state95 != 0) {
                fn_800FE8D8(entity, 1, 1, 7, 0);
            }
            if (entity->state95 > 1 && (fn_8019D630() & 1)) {
                fn_800FE8D8(entity, 1, 1, 8, 0);
            }
            return;
        }
    } else if (distance <= entity->value1042 * 120.00001f + 330.0f - 60.000004f) {
        if (fn_800137E0(entity, 0) != 0) {
            fn_800FE8D8(entity, 1, 1, 2, 0);
            return;
        }
    }
    if (entity->value7C4 <= 0.0f) {
        fn_800133F8(entity, 0);
    }
}
