#include "game.h"
#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_80214978[];
extern u8 lbl_802149EC[];
extern u8 lbl_80214A24[];
extern u8 lbl_80214A5C[];
extern u8 lbl_80214A94[];
extern u8 lbl_80214ACC[];
extern u8 lbl_80214B04[];
extern u8 lbl_80214B3C[];
extern u8 lbl_80214B74[];
void fn_800A28EC(GameEntity* entity, int a);
void fn_800A402C(GameEntity* entity);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800DD4C4(GameEntity* entity);
void fn_800A0A24(GameEntity* entity, int a);

/* Per-frame update: gravity, ground clamp, timed Game reset, per-kind handler */
void fn_80018E80(GameEntity* entity) {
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
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            if ((entity->value7EC -= step * 1.8f) < -22.0f) {
                entity->value7EC = -22.0f;
            }
            entity->transform.position.y += entity->value7EC * step;
        }
        if ((*(u32*)&entity->kind90 & 0xFFFF0000) != 0x01020000) {
            entity->flags7A8 &= ~0x40;
        }
        if (entity->transform.position.y < entity->referenceY) {
            if (entity->value7EC <= 0.0f) {
                if ((entity->flags7A8 & 0x40) && (entity->flags2FC & 0xFF000000) == 0x7F000000) {
                    goto done;
                }
                if (!(lbl_802C6280.transform.position.y - entity->transform.position.y >= 300.0f) ||
                    (entity->flags2FC & 0xFF000000) != 0x7F000000) {
                    goto clamp;
                }
                goto done;
            } else if ((entity->flags2FC & 0xFF000000) == 0x7F000000) {
                goto done;
            }
        clamp:
            entity->value260 = entity->referenceY;
            entity->transform.position.y = entity->referenceY;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->state7E7 = 0;
        }
    done:
        if ((s16)lbl_803381B0->value52470 != 0) {
            if ((entity->target7B8.z -= step) < 0.0f) {
                lbl_803381B0->value1BC8 = 0.0f;
                lbl_803381B0->value1BBC = 0.0f;
                lbl_803381B0->flagsA78 &= ~0x800000;
                lbl_803381B0->value52470 = 0;
            }
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_80214978[entity->kind90](entity);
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
        fn_800DD9A0(entity, lbl_802149EC);
        fn_800DD9A0(entity, lbl_80214A24);
        fn_800DD9A0(entity, lbl_80214A5C);
        fn_800DD9A0(entity, lbl_80214A94);
        fn_800DD9A0(entity, lbl_80214ACC);
        fn_800DD9A0(entity, lbl_80214B04);
        fn_800DD9A0(entity, lbl_80214B3C);
        fn_800DD9A0(entity, lbl_80214B74);
    }
    fn_800DD4C4(entity);
    fn_800A0A24(entity, 2);
}
