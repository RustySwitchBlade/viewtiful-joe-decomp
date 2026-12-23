#include "game.h"
#include "game_entity.h"

GameEntity *fn_800A1CC4(GameEntity *, int);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
f32 fn_800E93A0(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800EA3D0(GameVec3 *, GameVec3 *);
void fn_800FE8C0(GameEntity *, int, int);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
int fn_80129E1C(GameEntity *, int, int);
void PSVECSubtract(const GameVec3 *, const GameVec3 *, GameVec3 *);
void PSVECScale(const GameVec3 *, GameVec3 *, f32);

extern u8 lbl_8021F454[];

/* Moves the entity up at an increasing speed and changes flags7A8 at two heights, then cycles
   countA2 and its bit in flags17C. */
void fn_800BF5DC(GameEntity *entity) {
    f32 dt = lbl_803381B0->value52484;

    entity->transform.position.y += entity->value7EC * dt;
    entity->value7EC += 0.1f;
    if (entity->transform.position.y >= 900.0f) {
        entity->flags7A8 &= ~0x10;
    }
    if (entity->transform.position.y >= 4000.0f) {
        entity->flags7A8 |= 0x80000000;
    }
    fn_800DD9A0(entity, lbl_8021F454);
    entity->timerB0 += dt;
    if (entity->timerB0 >= 1.0f) {
        entity->countA2++;
        if (entity->countA2 > 2) {
            entity->countA2 = 0;
        }
        if (entity->countA2 == 1) {
            entity->flags17C &= ~0x40000000;
            entity->flags17C |= 0x20000000;
            entity->flags17C &= ~0x10000000;
        } else if (entity->countA2 == 2) {
            entity->flags17C &= ~0x40000000;
            entity->flags17C &= ~0x20000000;
            entity->flags17C |= 0x10000000;
        } else {
            entity->flags17C |= 0x40000000;
            entity->flags17C &= ~0x20000000;
            entity->flags17C &= ~0x10000000;
        }
        entity->timerB0 = 0.0f;
    }
}

/* Finds a target (0), rises for a time (1), then turns and moves towards the target's position,
   submitting a hit record at three points along the entity with fn_800FE970 (2). Every call, unless
   it returns early for state95 1 without a target, also moves values 274-276 towards 0xFF, 0x40 and
   0x40 and cycles countA2 as fn_800BF5DC does. */
void fn_800BF720(GameEntity *entity) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    GameEntity *target;
    GameVec3 v;

    switch (entity->state92) {
    case 0:
        if (entity->state95 == 1) {
            target = fn_800A1CC4(entity, 6);
        } else {
            target = fn_800A1CC4(entity, 0xFF);
        }
        if (target != NULL) {
            entity->owner1060 = target;
            entity->value7AC = target->transform.position.x;
            entity->angle7B0 = target->transform.position.y;
            entity->value7B4 = target->transform.position.z;
        } else {
            entity->value7AC = entity->transform.position.x;
            entity->angle7B0 = entity->transform.position.y + 2000.0f;
            entity->value7B4 = entity->transform.position.z;
        }
        entity->value7EC = 20.0f;
        entity->speed7F0 = 0.05235988f;
        entity->state2C0 = 0;
        entity->valueA4 = 0.0f;
        fn_80129E1C(entity, 0, 1);
        entity->state92++;
        /* fallthrough */
    case 1:
        entity->valueA4 += dt;
        if (entity->valueA4 < 50.0f) {
            entity->transform.position.y += dt * 20.0f;
        } else {
            entity->state92 = 2;
        }
        /* fallthrough */
    case 2:
        target = entity->owner1060;
        if (target != NULL) {
            if (entity->state95 == 1) {
                if (target->state94 == 6 && (target->flags8C & 1) && (target->flags8C & 2)) {
                    entity->value7AC = target->transform.position.x;
                    entity->angle7B0 = target->transform.position.y;
                    entity->value7B4 = target->transform.position.z;
                } else {
                    fn_800FE8C0(entity, 3, 0);
                }
            } else {
                if (target->state94 == 0xFF && (target->flags8C & 1) && (target->flags8C & 2)) {
                    entity->value7AC = target->transform.position.x;
                    entity->angle7B0 = target->transform.position.y;
                    entity->value7B4 = target->transform.position.z;
                } else {
                    fn_800FE8C0(entity, 3, 0);
                }
            }
        } else {
            if (entity->state95 == 1) {
                fn_800FE8C0(entity, 3, 0);
                return;
            }
            entity->timerAC += 150.0f;
        }
        entity->value7EC += dt * 2.0f;
        if (entity->value7EC >= 32.0f) {
            entity->value7EC = 32.0f;
        }
        if (entity->state95 == 1) {
            entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3 *)&entity->value7AC, entity->transform.rotation.y, dt * 0.10471976f);
            entity->transform.rotation.z += fn_800E93A0(&entity->transform.position, (GameVec3 *)&entity->value7AC, entity->transform.rotation.z, entity->speed7F0 * dt);
        } else {
            entity->transform.rotation.y += fn_800E9358(&entity->transform.position, (GameVec3 *)&entity->value7AC, entity->transform.rotation.y, dt * 0.05235988f);
            entity->transform.rotation.z += fn_800E93A0(&entity->transform.position, (GameVec3 *)&entity->value7AC, entity->transform.rotation.z, entity->speed7F0 * dt);
        }
        PSVECSubtract((GameVec3 *)&entity->value7AC, &entity->transform.position, &v);
        fn_800EA3D0(&v, &v);
        PSVECScale(&v, &v, entity->value7EC * dt);
        entity->transform.position.x += v.x;
        entity->transform.position.y += v.y;
        entity->transform.position.z += v.z;
        entity->timerAC += dt;
        if (entity->state2C0 != 0 || entity->timerAC >= 600.0f) {
            fn_800FE8C0(entity, 3, 0);
        } else {
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 150.0f;
            fn_800FE970(player, entity, 0, &v, 65.0f, 0x6800, 10);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 50.0f;
            fn_800FE970(player, entity, 0, &v, 65.0f, 0x6800, 10);
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -50.0f;
            fn_800FE970(player, entity, 0, &v, 65.0f, 0x6800, 10);
        }
        break;
    }

    entity->flags8C = (entity->flags8C & ~0x700) | 0x10;
    if (entity->value274 < 0xF9) {
        entity->value274 += dt * 6.0f;
    }
    if (entity->value274 > 0xF9) {
        entity->value274 = 0xFF;
    }
    if (entity->value275 > 0x40) {
        entity->value275 -= dt * 6.0f;
        if (entity->value275 < 0x40) {
            entity->value275 = 0x40;
        }
    } else if (entity->value275 < 0x40) {
        entity->value275 += dt * 6.0f;
        if (entity->value275 > 0x40) {
            entity->value275 = 0x40;
        }
    }
    if (entity->value276 > 0x40) {
        entity->value276 -= dt * 6.0f;
        if (entity->value276 < 0x40) {
            entity->value276 = 0x40;
        }
    } else if (entity->value276 < 0x40) {
        entity->value276 += dt * 6.0f;
        if (entity->value276 > 0x40) {
            entity->value276 = 0x40;
        }
    }
    entity->alpha277 = 0xFF;
    entity->timerB0 += dt;
    if (entity->timerB0 >= 1.0f) {
        entity->countA2++;
        if (entity->countA2 > 2) {
            entity->countA2 = 0;
        }
        if (entity->countA2 == 1) {
            entity->flags17C &= ~0x40000000;
            entity->flags17C |= 0x20000000;
            entity->flags17C &= ~0x10000000;
        } else if (entity->countA2 == 2) {
            entity->flags17C &= ~0x40000000;
            entity->flags17C &= ~0x20000000;
            entity->flags17C |= 0x10000000;
        } else {
            entity->flags17C |= 0x40000000;
            entity->flags17C &= ~0x20000000;
            entity->flags17C &= ~0x10000000;
        }
        entity->timerB0 = 0.0f;
    }
}
