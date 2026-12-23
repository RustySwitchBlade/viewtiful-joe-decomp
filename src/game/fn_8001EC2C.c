#include "game.h"
#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_80214DA8[];
extern u8 lbl_80214E2C[];
extern u8 lbl_80214E64[];
void fn_800A28EC(GameEntity* entity, int a);
void fn_800A402C(GameEntity* entity);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800DD4C4(GameEntity* entity);
void fn_800A0A24(GameEntity* entity, int a);

/* Per-frame update: ground clamp, per-kind handler, then a timed Game reset */
void fn_8001EC2C(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    entity->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        entity->mode15B = 0;
    }
    if (entity->mode15B == 0) {
        if (entity->transform.position.y > entity->limit2E0) {
            entity->value260 = entity->limit2E0;
            entity->transform.position.y = entity->limit2E0;
        }
        if (entity->transform.position.y < entity->referenceY) {
            entity->value260 = entity->referenceY;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->transform.position.y = entity->referenceY;
            entity->state7E7 = 0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_80214DA8[entity->kind90](entity);
        } else {
            entity->state830 = 0;
        }
        if (entity->flags7A8 & 1) {
            entity->transform.position.x = 0.0f;
        }
    } else if (entity->mode15B == 2) {
        fn_800A28EC(entity, 0);
    }
    if (entity->flags7A8 & 0x80000000) {
        fn_800A402C(entity);
        return;
    }
    *(f32*)&entity->valueA18 = 0.0f;
    entity->valueA1C = -120.00001f;
    entity->valueA20 = 200.0f;
    if (!(entity->flags7A8 & 0x10)) {
        fn_800DD9A0(entity, lbl_80214E2C);
        fn_800DD9A0(entity, lbl_80214E64);
    }
    fn_800DD4C4(entity);
    fn_800A0A24(entity, 2);
    if (entity->flag7D0 != 0) {
        if ((entity->timerB0 -= step) < 0.0f) {
            lbl_803381B0->value1BC8 = 0.0f;
            lbl_803381B0->flagsA78 &= ~0x800000;
            lbl_803381B0->value1BA8 = 0.0f;
            lbl_803381B0->value1BB4 = 0.0f;
            entity->flag7D0 = 0;
        }
    }
}
