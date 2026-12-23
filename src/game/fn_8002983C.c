#include "game.h"
#include "game_entity.h"

f32 fn_80032E28(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
void fn_80029B94(GameEntity* entity);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
f32 fn_80032DE0(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* Fades out, warps to target7B8, fades back in, then resumes unless still near the player */
void fn_8002983C(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    int step;
    u8 state;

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
    state = step;
    switch (state) {
    case 0:
        entity->state830 = state;
        entity->timerB0 = 0.0f;
        fn_800A42C4(entity, 5, 0, 1, 6);
        entity->flagsA24 &= ~2;
        entity->timer9D4 = 0.0f;
        entity->flags8C = (entity->flags8C & ~0x9700) | 0x2014;
        entity->flags7A8 |= 0x10;
        entity->object774->flagsD0 |= 0x1000;
        entity->state92++;
        break;
    case 1:
        fn_800E36CC(entity);
        if (entity->alpha277 <= 6) {
            entity->alpha277 = 0;
        } else {
            entity->alpha277 -= 7;
        }
        if (entity->timer9D4 > 20.0f) {
            entity->alpha277 = 0;
            entity->timer9D4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        if (!(*(u32*)&entity->valueA1C & 1)) {
            entity->state92 = step + 1;
        }
        break;
    case 3:
        fn_80029B94(entity);
        *(GameVec3*)((u8*)entity + 0x25C) = entity->transform.position = entity->target7B8;
        entity->alpha277 = 0;
        entity->timer9D4 = 0.0f;
        entity->referenceY = entity->transform.position.y;
        entity->state92++;
        fn_80129E1C(entity, (fn_8019D630() & 1) | 0x1E, 0);
        break;
    case 4:
        if (entity->alpha277 > 0xEB) {
            if (ABS(fn_80032DE0(entity)) < 100.0f) {
                entity->state92 = 1;
                entity->timer9D4 = 0.0f;
                break;
            }
            entity->alpha277 = 0xFF;
            entity->flags8C = (entity->flags8C | 0x9700) & ~0x10;
            entity->flags7A8 &= ~0x10;
            entity->object774->flagsD0 &= ~0x1000;
            fn_800FE8C0(entity, 1, 0);
        } else {
            entity->alpha277 += 20;
        }
        break;
    }
}
