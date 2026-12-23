#include "game.h"
#include "game_entity.h"

f32 fn_80032E28(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
void fn_80029B94(GameEntity* entity);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
void fn_8002DAF0(GameEntity* entity);
void fn_80032FC0(const GameVec3* a, const GameVec3* b, GameVec3* out);
f32 PSVECMag(const GameVec3* v);
void fn_800EA3D0(GameVec3* input, GameVec3* output);
void PSVECScale(const GameVec3* src, GameVec3* dst, f32 scale);
void PSVECAdd(const GameVec3* a, const GameVec3* b, GameVec3* ab);
f32 fn_80032DE0(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* Fades out, glides to target7B8, fades back in, then resumes unless still near the player */
void fn_80029394(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    u8 step;
    GameVec3 rest;

    entity->angle2EC = fn_80032E28(entity);
    entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    entity->timer9D4 += frame;
    step = entity->state92;
    switch (step) {
    case 0:
        entity->state830 = step;
        entity->timerB0 = 0.0f;
        fn_800A42C4(entity, 5, 0, 1, 6);
        entity->flagsA24 &= ~2;
        entity->flags8C = (entity->flags8C & ~0x9700) | 0x14;
        entity->timer9D4 = 0.0f;
        entity->state7E7 = 1;
        entity->flags7A8 |= 0x70;
        entity->object774->flagsD0 |= 0x1000;
        entity->state92++;
        break;
    case 1:
        if (entity->alpha277 <= 99) {
            entity->alpha277 = 100;
            entity->timer9D4 = 0.0f;
            fn_80029B94(entity);
            fn_80129E1C(entity, (fn_8019D630() & 1) | 0x1E, 0);
            entity->timerAC = 0.0f;
            entity->timerB0 = 0.0f;
            *(GameVec3*)&entity->value7C4 = entity->target7B8;
            entity->state92++;
        } else {
            entity->alpha277 -= 7;
        }
        break;
    case 2:
        if ((entity->timerB0 += frame) >= 3.0f) {
            entity->timerB0 = 0.0f;
            fn_8002DAF0(entity);
        }
        fn_80032FC0((GameVec3*)&entity->value7C4, &entity->transform.position, &rest);
        fn_80032FC0(&entity->target7B8, &entity->transform.position, (GameVec3*)&entity->value7AC);
        if (PSVECMag((GameVec3*)&entity->value7AC) <= frame * 25.0f || PSVECMag(&rest) < frame * 5.0f || entity->timerAC > 90.0f) {
            entity->transform.position = entity->target7B8;
            entity->timer9D4 = 0.0f;
            entity->referenceY = entity->transform.position.y;
            entity->flags7A8 &= ~0x40;
            entity->state92++;
            break;
        }
        fn_800EA3D0((GameVec3*)&entity->value7AC, (GameVec3*)&entity->value7AC);
        PSVECScale((GameVec3*)&entity->value7AC, (GameVec3*)&entity->value7AC, frame * 25.0f);
        *(GameVec3*)&entity->value7C4 = entity->transform.position;
        PSVECAdd((GameVec3*)&entity->value7AC, &entity->transform.position, &entity->transform.position);
        *(GameVec3*)((u8*)entity + 0x25C) = entity->transform.position;
        entity->referenceY = entity->transform.position.y;
        entity->timerAC += frame;
        break;
    case 3:
        if (entity->alpha277 > 0xEB) {
            if (ABS(fn_80032DE0(entity)) < 100.0f) {
                entity->state92 = 1;
                entity->timer9D4 = 0.0f;
                break;
            }
            entity->alpha277 = 0xFF;
            entity->flags7A8 &= ~0x70;
            entity->flags8C = (entity->flags8C | 0x9700) & ~0x10;
            entity->state7E7 = 0;
            entity->object774->flagsD0 &= ~0x1000;
            if (entity->state91 == 7) {
                fn_800FE8C0(entity, 1, 0x16);
            } else if (entity->state91 == 1) {
                fn_800FE8C0(entity, 1, 0);
            } else if (entity->state91 == 0x13 || entity->state91 == 0x17) {
                fn_800FE8C0(entity, 1, 0x10);
            }
        } else {
            entity->alpha277 += 20;
        }
        break;
    }
}
