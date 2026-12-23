#include "game.h"
#include "game_entity.h"

f32 cosf(f32);
f32 sinf(f32);
void PSMTXMultVec(GameMatrix m, const GameVec3* in, GameVec3* out);
GameWorldObject* fn_80058758(GameEntity* entity);
void fn_800587D0(GameEntity* entity);
void* fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8, u8);
int fn_800A1BEC(int type);
void fn_800DD9A0(GameEntity* entity, const void* table);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
f32 fn_800E9124(const GameVec3* a, const GameVec3* b);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void fn_800FE8C0(GameEntity* entity, int a, int b);
GameEntity* fn_8019D610(u32 id, int a);
s32 fn_8019D630(void);
void fn_801A7E7C(GameEntity* entity, s32, s32, s32, s32, s32);

extern const u8 lbl_80217A78[];

#define VALUEC9(o) ((o)->padC8[1])

/* Placeholder: the last constant of fn_800579C8; it keeps this unit's pool 8-aligned. */
const f32 lbl_801FAAB8 __attribute__((section(".rodata"))) = 30.0f;

/* Eight angles, 45 degrees apart. */
const f32 lbl_801FAABC[8] = {
    1.5707964f, 0.7853982f, 0.0f, -0.7853982f, -1.5707964f, -2.3561945f, 3.1415927f, 2.3561945f,
};

/* State 0 picks an angle and a starting speed, state 1 moves along z on a cosine, state 2 moves along the angle
   with a rising speed and, when the timer runs out, changes state or starts over. */
void fn_80057A4C(GameEntity* entity) {
    GameVec3 step;
    GameVec3 angles;
    GameMatrix matrix;
    GameVec3 target;
    GameEntity* player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;

    fn_800587D0(entity);
    fn_801A7E7C(entity, 0x10, 0x10, 0, 0x30, 0);
    switch (entity->state92) {
    case 0: {
        GameEntity* model = fn_8019D610(player->value84, 1);
        target.x = model->transform.position.x + player->transform.position.x;
        target.y = model->transform.position.y + player->transform.position.y;
        target.z = model->transform.position.z + player->transform.position.z;
        if (fn_800E90A4(&entity->transform.position, &target) < 96100.0f) {
            s32 index = fn_8019D630() & 3;
            if (entity->transform.position.z < player->transform.position.z) {
                index += 2;
                entity->value7AC = lbl_801FAABC[index];
            } else {
                index = (index + 3) & 7;
                entity->value7AC = lbl_801FAABC[index];
            }
            entity->valueA8 = -3.0f;
        } else {
            target.x = player->transform.position.x;
            target.y = player->transform.position.y + 100.0f;
            target.z = player->transform.position.z;
            entity->value7AC = -fn_800E9124(&entity->transform.position, &target);
            entity->valueA8 = -5.0f;
        }
        entity->angle7B0 = 0.0f;
        entity->value7B4 = 0.0f;
        entity->target7B8.x = 0.0f;
        entity->target7B8.y = player->transform.position.y + 230.0f;
        entity->target7B8.z = 0.0f;
        entity->valueA4 = 0.0f;
        entity->state92++;
    }
    case 1:
        entity->transform.position.z += cosf(entity->value7B4) * 3.0f * dt;
        entity->value7B4 += dt;
        entity->valueA4 += dt;
        if (entity->valueA4 >= entity->flags98 + 30.0f) {
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        step.x = 0.0f;
        step.y = 0.0f;
        step.z = entity->valueA8 * dt;
        entity->valueA8 += dt * 0.5f;
        if (entity->valueA8 > 6.0f) {
            entity->valueA8 = 6.0f;
        }
        angles.x = entity->value7AC;
        angles.y = 0.0f;
        angles.z = 0.0f;
        fn_800F89C4(matrix, angles);
        PSMTXMultVec(matrix, &step, &step);
        entity->transform.position.x += step.x;
        entity->transform.position.y += step.y;
        entity->transform.position.z += step.z;
        entity->valueA4 += dt;
        if (entity->valueA4 >= entity->flags98 + 50.0f) {
            GameEntity* model = fn_8019D610(player->value84, 1);
            target.x = model->transform.position.x + player->transform.position.x;
            target.y = model->transform.position.y + player->transform.position.y;
            target.z = model->transform.position.z + player->transform.position.z;
            if (fn_800E90A4(&entity->transform.position, &target) < 67600.0f) {
                if (fn_800A1BEC(0x12) > 1) {
                    fn_800FE8C0(entity, 1, 2);
                } else {
                    fn_800FE8C0(entity, 1, 3);
                }
            } else {
                entity->state92 = 0;
            }
        }
        break;
    }
}

/* State 0 sets flags; states 2 and 4 fill the two object slots if they are empty; state 5 runs its timer up to 60,
   then writes to both objects and clears the slots; states 6 to 8 each call fn_8009F3C4 when the timer passes 40,
   and the last of them changes the entity's state. */
void fn_80057E48(GameEntity* entity) {
    f32 dt = lbl_803381B0->value52484;
    GameWorldObject* object;

    switch (entity->state92) {
    case 0:
        entity->flags8C |= 0x9000;
        entity->alpha277 = 0xFF;
        entity->flags7A8 &= ~0x10;
        fn_801A7E7C(entity, 0x10, 0, 0, 0, 0);
        entity->valueA4 = 0.0f;
        entity->state92++;
        /* fall through */
    case 1:
        entity->valueA4 += dt;
        if (entity->valueA4 >= 60.0f) {
            entity->state92++;
        }
        break;
    case 2:
        if (entity->objectFE0 == NULL) {
            entity->objectFE0 = fn_80058758(entity);
        }
        entity->state92++;
        break;
    case 3:
        entity->state92++;
        break;
    case 4:
        if (entity->objectFE4 == NULL) {
            entity->objectFE4 = fn_80058758(entity);
        }
        entity->value796 = 0;
        entity->valueA4 = 0.0f;
        entity->state92++;
        /* fall through */
    case 5:
        if (entity->value796 == 0) {
            fn_800DD9A0(entity, lbl_80217A78);
        }
        entity->valueA4 += dt;
        if (entity->valueA4 >= 60.0f) {
            if (entity->objectFE0 != NULL) {
                object = entity->objectFE0;
                VALUEC9(object) = 1;
                object->valueA4 = 3;
                entity->objectFE0 = NULL;
            }
            if (entity->objectFE4 != NULL) {
                object = entity->objectFE4;
                VALUEC9(object) = 1;
                object->valueA4 = 3;
                entity->objectFE4 = NULL;
            }
            entity->valueA4 = 1000.0f;
            entity->state92++;
        }
        break;
    case 6:
    case 7:
    case 8:
        entity->valueA4 += dt;
        if (entity->valueA4 > 40.0f) {
            fn_8009F3C4(-1, 0x16B003, 0x58, 0, 0xFF, 0.0f, 0.0f, entity->transform.position.y,
                        entity->transform.position.z, 0x202, entity->value831, entity->group794);
            entity->valueA4 = 0.0f;
            if (entity->state92 == 8) {
                fn_800FE8C0(entity, 1, 1);
            } else {
                entity->state92++;
            }
        }
        break;
    }
}

/* State 0 sets flags; states 2 and 4 fill the two object slots if they are empty; state 5 runs its timer up to 120,
   then writes to both objects and clears the slots; state 6 moves the entity along y and z with a steadily turning
   angle; state 7 makes two calls to fn_8009F3C4 and changes the entity's state. */
void fn_800580D8(GameEntity* entity) {
    f32 dt = lbl_803381B0->value52484;
    GameWorldObject* object;

    switch (entity->state92) {
    case 0:
        entity->flags8C |= 0x9000;
        entity->alpha277 = 0xFF;
        entity->flags7A8 &= ~0x10;
        fn_801A7E7C(entity, 0x10, 0, 0, 0, 0);
        entity->valueA4 = 0.0f;
        entity->state92++;
        /* fall through */
    case 1:
        entity->valueA4 += dt;
        if (entity->valueA4 >= 120.0f) {
            entity->state92++;
        }
        break;
    case 2:
        if (entity->objectFE0 == NULL) {
            entity->objectFE0 = fn_80058758(entity);
        }
        entity->state92++;
        break;
    case 3:
        entity->state92++;
        break;
    case 4:
        if (entity->objectFE4 == NULL) {
            entity->objectFE4 = fn_80058758(entity);
        }
        entity->valueA4 = 0.0f;
        entity->state92++;
        /* fall through */
    case 5:
        entity->valueA4 += dt;
        if (entity->valueA4 >= 120.0f) {
            if (entity->objectFE0 != NULL) {
                object = entity->objectFE0;
                VALUEC9(object) = 1;
                object->valueA4 = 3;
                entity->objectFE0 = NULL;
            }
            if (entity->objectFE4 != NULL) {
                object = entity->objectFE4;
                VALUEC9(object) = 1;
                object->valueA4 = 3;
                entity->objectFE4 = NULL;
            }
            entity->state92++;
            entity->value7AC = 0.0f;
            entity->valueA4 = 0.0f;
            entity->angle7B0 = 10.0f;
        }
        break;
    case 6:
        entity->value7AC += dt * 0.3f;
        while (entity->value7AC >= 3.1415927f) {
            entity->value7AC -= 6.2831855f;
        }
        while (entity->value7AC <= -3.1415927f) {
            entity->value7AC += 6.2831855f;
        }
        entity->transform.position.y += dt * 2.0f;
        entity->transform.position.y += cosf(entity->value7AC) * entity->angle7B0 * dt;
        entity->transform.position.z += sinf(entity->value7AC) * entity->angle7B0 * dt;
        entity->valueA4 += dt;
        if (entity->valueA4 >= 120.0f) {
            entity->state92++;
        }
        break;
    case 7:
        fn_8009F3C4(-1, 0x163007, 0x12, 1, 0xFF, 0.0f, 0.0f, entity->transform.position.y,
                    entity->transform.position.z, 0x202, entity->value831, entity->group794);
        fn_8009F3C4(-1, 0x163007, 0x12, 2, 0xFF, 0.0f, 0.0f, entity->transform.position.y,
                    entity->transform.position.z, 0x202, entity->value831, entity->group794);
        entity->flags8C &= ~0x8000;
        fn_800FE8C0(entity, 1, 4);
        break;
    }
}
