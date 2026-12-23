#include "game.h"

typedef struct {
    u8 data[0x38];
} Entry38;

extern f32 lbl_80338110;
extern Entry38 lbl_80218588[];
extern Entry38 lbl_802186D8[];
extern void (*lbl_80218908[])(GameEntity *entity);

double fabs(double);
void fn_80003568(void);
s32 fn_80005378(s32, s32, f32);
void fn_80068610(GameEntity *entity, f32, f32);
void fn_800686BC(GameEntity *entity);
void fn_800689F4(GameEntity *entity, GameEntity *partA, GameEntity *partC, GameEntity *partB, GameEntity *partD);
void fn_80068EDC(GameEntity *entity);
void fn_80069034(GameEntity *entity);
void fn_800A28EC(GameEntity *entity, s32);
void fn_800A3E60(GameEntity *entity, Entry38 *table, s32 count);
void fn_800A3EB0(GameEntity *entity);
void fn_800A402C(GameEntity *entity);
void fn_800DD4C4(GameEntity *entity);
s32 fn_80129E1C(GameEntity *entity, s32 sound, s32 b);
void fn_8019C5C0(GameEntity *entity);

/*
 * Copies value52484 to lbl_80338110 and picks value9E8. While mode15B is 0 it calls the lbl_80218908 handler for
 * kind90; before that, if flags21C & 1 is set, it moves the entity in z, keeps its y between referenceY and limit2E0
 * and turns rotation.x back toward 0 once y has reached referenceY. With the top bit of flags7A8 set it releases the
 * four linked entities and itself.
 */
void fn_80065A98(GameEntity *entity)
{
    lbl_80338110 = lbl_803381B0->value52484;
    if ((entity->flagsA14 & 0x20000) && entity->referenceY < entity->valueA0C) {
        entity->referenceY = entity->valueA0C;
    }
    if (lbl_803381B0->flagsA70 & 0x08000000) {
        entity->value9E8 = 300.0f;
    } else {
        if (entity->state94 != 0x97) {
            entity->value9E8 = 400.0f;
        } else {
            entity->value9E8 = 600.0f;
        }
        if (entity->flagsA14 & 0x01000000) {
            entity->value9E8 = 300.0f;
        }
    }
    if (entity->state94 == 0x97) {
        entity->value1050 = 100;
    }
    if (lbl_803381B0->value52430 == 0) {
        entity->mode15B = 0;
    }
    if (entity->mode15B == 0) {
        if (entity->flags21C & 1) {
            fn_800686BC(entity);
            entity->transform.position.z += entity->offset268.z * lbl_80338110;
            if (entity->transform.position.y > entity->limit2E0) {
                entity->transform.position.y = entity->limit2E0;
            }
            if (entity->transform.position.y <= entity->referenceY) {
                entity->transform.position.y = entity->referenceY;
                entity->value7EC = 0.0f;
            }
            entity->flagsA14 &= ~0x08000000;
            if (!(entity->flags7A8 & 0x20) && entity->transform.position.y <= entity->referenceY) {
                if (entity->transform.position.y < entity->value260) {
                    fn_80005378(2, 10, 10.0f);
                    fn_80129E1C(entity, 7, 0);
                }
                entity->transform.rotation.x += fn_800E9408(entity->transform.rotation.x, 0.0f, lbl_80338110 * 0.034906585f);
                while (entity->transform.rotation.x >= GAME_PI) {
                    entity->transform.rotation.x -= GAME_TAU;
                }
                while (entity->transform.rotation.x <= -GAME_PI) {
                    entity->transform.rotation.x += GAME_TAU;
                }
                if (fabs(entity->transform.rotation.x) <= 1.1920928955078125e-07) {
                    entity->flagsA14 |= 0x08000000;
                    fn_80068610(entity, 0.0f, 2.0f);
                    if (entity->value1CC - entity->transform.rotation.x > 1.1920929e-07f) {
                        fn_80005378(2, 10, 10.0f);
                        fn_80129E1C(entity, 7, 0);
                    }
                }
            }
            fn_80069034(entity);
            if (entity->kind90 != 0 && entity->state94 != 0x97) {
                fn_800689F4(entity, entity->owner1060, entity->owner1068, entity->child1064, entity->link106C);
            }
        }
        lbl_80218908[entity->kind90](entity);
    } else if (entity->mode15B == 2) {
        fn_800A28EC(entity, 0);
    }
    fn_80068EDC(entity);
    if (entity->flags7A8 & 0x80000000) {
        fn_8019C5C0(entity->owner1060);
        fn_8019C5C0(entity->child1064);
        fn_8019C5C0(entity->owner1068);
        fn_8019C5C0(entity->link106C);
        fn_80003568();
        fn_800A402C(entity);
    } else {
        if (entity->state94 != 0x97) {
            fn_800A3E60(entity, lbl_80218588, 6);
        } else {
            fn_800A3E60(entity, lbl_802186D8, 6);
        }
        fn_800A3EB0(entity);
        fn_800DD4C4(entity);
        entity->value9DC = entity->referenceY;
    }
}
