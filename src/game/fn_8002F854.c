#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

typedef struct HitResult {
    u8 pad0[0x5C];
    u32 flags5C;
} HitResult;

extern u8 lbl_80217544[];
extern u8 lbl_8021757C[];
void fn_8002DDA0(GameEntity* entity, int a, int b);
f32 fn_80032CF8(GameEntity* entity);
f32 fn_80032E28(GameEntity* entity);
void fn_8004DFE0(GameEntity* entity, int a);
void fn_800A1780(GameEntity* entity, const GameVec3* v, f32 a);
void fn_800A1B68(GameEntity* entity);
HitResult* fn_800DD9A0(GameEntity* entity, const void* table);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800FAC90(GameEntity* entity, int a, f32 range);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);

/* Moves until the absolute value of fn_80032CF8 is under 150, then runs states 3-8 up to five times and leaves
   from state 4 of a sixth round. count9BC counts the times fn_800FAC90 returned a positive value; in that sixth
   round, 5 of them lead to state 10, fewer to state 0 */
void fn_8002F854(GameEntity* entity) {
    f32 range = 62500.0f;
    f32 frame = lbl_803381B0->value52484;
    f32 distance;
    GameVec3 v;
    HitResult* hit;

    entity->valueA4 += frame;
    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 0x16, 0);
        entity->count9BC = 0;
        entity->value2E8 = 800.0f;
        entity->flags7A8 &= ~0x10;
        fn_800A1B68(entity);
        entity->value796 = 0;
        entity->timer7DC = 0.0f;
        entity->flags7A8 &= ~0x100;
        entity->state1041 = 1;
        entity->value1050 = 50;
        fn_8004DFE0(entity, 0);
        fn_800E348C(entity, 12, 0, 1, 2);
        entity->angle2EC = fn_80032E28(entity);
        entity->countA2 = 0;
        entity->index9C = 0;
        entity->valueA4 = 0.0f;
        entity->state92 = 1;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(entity, frame * 12.0f, entity->transform.rotation.y);
        distance = ABS(fn_80032CF8(entity));
        if (distance < 150.0f) {
            if (entity->valueA4 > 30.0f) {
                entity->index9C = 0;
                entity->state92 = 3;
            } else {
                entity->state92++;
            }
        }
        break;
    case 2:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        distance = ABS(fn_80032CF8(entity));
        if (entity->valueA4 > 30.0f) {
            if (distance > 350.0f) {
                fn_8004DFE0(entity, 1);
                fn_8002DDA0(entity, 1, 7);
            } else if (entity->value1042 != 0) {
                entity->valueA4 = 0.0f;
            } else {
                entity->state92++;
            }
        }
        break;
    case 3:
        fn_800E348C(entity, 12, 0, 1, 2);
        entity->angle2EC = fn_80032E28(entity);
        entity->valueA4 = 0.0f;
        entity->countA0 = 0;
        entity->value9E = fn_8019D630() & 1;
        v.x = 0.0f;
        v.y = entity->value9E != 0 ? 120.0f : 30.0f;
        if (entity->index9C <= 4) {
            if (fn_80032CF8(entity) > 0.0f) {
                v.z = entity->transform.rotation.y > 1.5707964f ? 110.0f : 160.0f;
            } else {
                v.z = entity->transform.rotation.y > 1.5707964f ? -160.0f : -110.0f;
            }
            fn_800A1780(entity, &v, 1.1f);
        }
        entity->value9E0 = 0.0f;
        if (entity->index9C <= 4) {
            if (entity->value9E != 0) {
                fn_80129E1C(entity, 2, 0);
            } else {
                fn_80129E1C(entity, 0, 0);
            }
        }
        fn_800E36CC(entity);
        entity->state92++;
        break;
    case 4:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 12.0f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->flags174 & 0x10000) {
            if (++entity->countA0 > 1) {
                entity->value796 = 0;
                entity->countA0 = 0;
                if (entity->transform.position.y < 550.0f) {
                    fn_8002DDA0(entity, 1, 2);
                    return;
                }
                if (entity->index9C > 4) {
                    fn_8004DFE0(entity, 1);
                    if (entity->count9BC == 5) {
                        entity->state830 = 0;
                        entity->value1050 = 0;
                        entity->state1041 = 0;
                        fn_8002DDA0(entity, 1, 10);
                    } else {
                        fn_8002DDA0(entity, 1, 0);
                    }
                } else {
                    if (entity->value9E & 1) {
                        fn_800E348C(entity, 10, 0, 1, 6);
                        entity->state92 = 5;
                    } else {
                        fn_800E348C(entity, 11, 0, 1, 6);
                        entity->state92 = 7;
                    }
                    entity->value796 = 0;
                }
            }
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        fn_800E36CC(entity);
        if (!(entity->valueDC > 0.0f)) {
            if (entity->value796 != 0 && entity->state93 == 0) {
                entity->state93 = 1;
            }
            if (entity->state93 == 0) {
                hit = NULL;
                if (entity->state92 == 5) {
                    hit = fn_800DD9A0(entity, lbl_80217544);
                } else if (entity->state92 == 7) {
                    hit = fn_800DD9A0(entity, lbl_8021757C);
                }
                if (hit != NULL && entity->index9C == 4) {
                    hit->flags5C &= ~0x100;
                }
                if (entity->state92 == 5) {
                    if (fn_800FAC90(entity, 1, range) > 0) {
                        entity->state92 = 6;
                        entity->count9BC++;
                    }
                    if (entity->count9BC == 5) {
                        entity->countA0 = 100;
                        break;
                    }
                } else if (entity->state92 == 7) {
                    if (fn_800FAC90(entity, 0, range) > 0) {
                        entity->state92 = 8;
                        entity->count9BC++;
                    }
                    if (entity->count9BC == 5) {
                        entity->countA0 = 100;
                        break;
                    }
                }
            }
            entity->value796 = 0;
        }
        if (entity->flags174 & 0x10000) {
            entity->state93 = 0;
            entity->value796 = 0;
            if (++entity->countA0 > 1) {
                distance = ABS(fn_80032CF8(entity));
                if (distance > 350.0f) {
                    fn_8004DFE0(entity, 1);
                    fn_8002DDA0(entity, 1, 7);
                } else {
                    entity->index9C++;
                    entity->state92 = 3;
                }
            }
        }
        break;
    }
    if ((entity->flags9B6 & 0x40) && entity->objectFEC != NULL) {
        if (entity->countA2++ > 15 && !(lbl_803381B0->flagsAA4 & 0x40000000)) {
            fn_80129E1C(entity, 0x24, 0);
            entity->countA2 = 0;
        }
    }
}
