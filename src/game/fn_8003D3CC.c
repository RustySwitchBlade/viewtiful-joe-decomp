#include "game.h"
#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_802169BC[];
extern u8 lbl_80216A60[];
extern u8 lbl_80216AD0[];
void fn_800A28EC(GameEntity* entity, int a);
void fn_800A402C(GameEntity* entity);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800DD4C4(GameEntity* entity);

/* Per-frame update: gravity, ground clamp, then the per-kind handler */
void fn_8003D3CC(GameEntity* entity) {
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
        if (!(entity->flags7A8 & 0x20)) {
            if ((entity->value7EC -= step * 1.8f) < -22.0f) {
                entity->value7EC = -22.0f;
            }
            entity->transform.position.y += entity->value7EC * step;
        }
        if (entity->transform.position.y < entity->referenceY && !(entity->flags7A8 & 0x40)) {
            entity->value260 = entity->referenceY;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->transform.position.y = entity->referenceY;
            entity->state7E7 = 0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_802169BC[entity->kind90](entity);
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
    if (!(entity->flags7A8 & 0x10)) {
        fn_800DD9A0(entity, lbl_80216A60);
        fn_800DD9A0(entity, lbl_80216AD0);
    }
    fn_800DD4C4(entity);
}
