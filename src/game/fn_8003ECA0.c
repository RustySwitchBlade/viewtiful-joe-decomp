#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800067D0(int group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 GameVec3* b, GameVec3* c, int d);
f32 fn_800E91BC(const GameVec3* a, const GameVec3* b);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800E36CC(void* object);
f32 sinf(f32 x);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
GameEntity* fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_8003BCFC(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Turns to 45 degrees past the direction of position19E8 while x moves out to 200 and y bobs on a sine, then spawns
 * one linked 0x2B707 entity and a row of 0x40007 entities along z, 250 apart: five going one way, or pairs closing in
 * from 500 either side and a last one in the middle */
void fn_8003ECA0(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameVec3 a;
    GameVec3 b;
    f32 angle;
    GameEntity* child;

    fn_800067D0((s8)entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &a, &b, 0);
    angle = fn_800E91BC(&a, &lbl_803381B0->position19E8) + 0.7853982f;
    entity->transform.rotation.y += fn_800E93E8(b.y, angle, step * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x80000004, 0, 0, 9);
        entity->flags7A8 = (entity->flags7A8 & ~1) | 0x20;
        if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 4, 0);
        } else if (fn_8019D630() & 1) {
            fn_80129E1C(entity, 5, 0);
        } else {
            fn_80129E1C(entity, 6, 0);
        }
        entity->valueA4 = 0.0f;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if ((entity->transform.position.x += 10.0f) >= 200.0f) {
            entity->transform.position.x = 200.0f;
        }
        entity->angle7B0 += step * 0.4f;
        while (entity->angle7B0 >= 3.1415927f) {
            entity->angle7B0 -= 6.2831855f;
        }
        while (entity->angle7B0 <= -3.1415927f) {
            entity->angle7B0 += 6.2831855f;
        }
        entity->transform.position.y += sinf(entity->angle7B0) * 1.1f;
        if (entity->transform.position.y >= 200.0f) {
            entity->transform.position.y -= 2.0f;
        }
        entity->timerAC += step;
        if (entity->transform.position.x >= 200.0f) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800A42C4(entity, 0x80000008, 0, 0, 3);
        entity->value7D1++;
        fn_80129E1C(entity, 9, 0);
        entity->state92++;
    case 3:
        entity->angle7B0 += step * 0.4f;
        while (entity->angle7B0 >= 3.1415927f) {
            entity->angle7B0 -= 6.2831855f;
        }
        while (entity->angle7B0 <= -3.1415927f) {
            entity->angle7B0 += 6.2831855f;
        }
        entity->transform.position.y += sinf(entity->angle7B0) * 4.1f;
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 4:
        fn_800A42C4(entity, 0x80000009, 0, 1, 1);
        child = fn_8009F3C4(-1, 0x2B707, 0x6E, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        if (child != NULL) {
            fn_800EA618(&child->unk250, entity, 7);
            child->value7D8 = entity->kind90;
            child->value7D9 = entity->state91;
            child->value7DA = entity->state92;
            child->value7DB = entity->state93;
            child->flags178 |= 0x80000;
        }
        entity->toggle7D2 = fn_8019D630() & 3;
        entity->value7C4 = player->value2954;
        entity->countA2 = 0;
        entity->value7C8 = 0.0f;
        entity->value7CC = 3000.0f;
        entity->state93 = 0;
        entity->state92++;
        fn_80129E1C(entity, 0x22, 0);
        fn_80129E1C(entity, 0x23, 0);
        if (entity->toggle7D2 != 3) {
            if (entity->toggle7D2 & 1) {
                entity->value7CC += entity->state93 * 250.0f + -500.0f;
            } else {
                entity->value7CC += 500.0f - entity->state93 * 250.0f;
            }
        }
    case 5:
        if (fn_800E36CC(entity) != 0 && ++entity->countA2 > 1) {
            entity->countA2 = 0;
            if (entity->toggle7D2 == 3) {
                if (entity->state93 > 1) {
                    fn_800F47C8(-1, 0x40007, 0x96, 0, 0xFF, 0.0f, 0.0f, 0.0f, entity->value7CC, 0x202, 0);
                } else {
                    fn_800F47C8(-1, 0x40007, 0x96, 0, 0xFF, 0.0f, 0.0f, 0.0f,
                                entity->value7CC - 500.0f + entity->state93 * 250.0f, 0x202, 0);
                    fn_800F47C8(-1, 0x40007, 0x96, 0, 0xFF, 0.0f, 0.0f, 0.0f,
                                entity->value7CC + 500.0f - entity->state93 * 250.0f, 0x202, 0);
                }
                if (++entity->state93 > 2) {
                    entity->state830 = 0;
                    fn_8003BCFC(entity);
                    fn_800FE8C0(entity, 1, 0);
                }
            } else {
                if (entity->toggle7D2 & 1) {
                    entity->value7C8 = entity->value7C4 - player->value2954;
                    fn_800F47C8(-1, 0x40007, 0x96, 0, 0xFF, 0.0f, 0.0f, 0.0f, entity->value7CC + entity->value7C8,
                                0x202, 0);
                    entity->value7CC += 250.0f;
                } else {
                    entity->value7C8 = entity->value7C4 - player->value2954;
                    fn_800F47C8(-1, 0x40007, 0x96, 0, 0xFF, 0.0f, 0.0f, 0.0f, entity->value7CC + entity->value7C8,
                                0x202, 0);
                    entity->value7CC -= 250.0f;
                }
                if (++entity->state93 > 4) {
                    entity->state830 = 0;
                    fn_8003BCFC(entity);
                    fn_800FE8C0(entity, 1, 0);
                }
            }
        }
        break;
    }
}

void fn_8003F4E0(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;
    f32 turn;
    f32 zero;
    GameEntity* child;

    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x8000000D, 0, 0, 4);
        fn_80129E1C(entity, 0xA, 0);
        entity->angle2EC = 0.0f;
        entity->state92++;
    case 1:
        turn = fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 0.10471976f);
        entity->transform.rotation.y += turn;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (fn_800E36CC(entity) != 0 && turn == 0.0f) {
            entity->state92++;
        }
        if ((entity->transform.position.x -= 10.0f) < 0.0f) {
            entity->transform.position.x = 0.0f;
        }
        if (entity->transform.position.x <= 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        zero = 0.0f;
        entity->timerAC = zero;
        child = fn_8009F3C4(-1, 0x6B707, 0x6E, 2, zero, 0xFF, zero, zero, zero, 0x202, 0xFF, 0);
        if (child != NULL) {
            child->transform.position = entity->transform.position;
            child->transform.position.x = zero;
            child->transform.position.y += 230.0f;
            child->transform.position.z -= 30.0f;
        }
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        if ((entity->timerAC += step) >= 300.0f) {
            if (entity->value7D1 & 1) {
                fn_800FE8C0(entity, 1, 3);
            } else {
                fn_800FE8C0(entity, 1, 4);
            }
        }
        break;
    }
}
