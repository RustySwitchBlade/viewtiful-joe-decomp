#include "game.h"
#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_80214F7C[];
extern u8 lbl_80214FE8[];
extern u8 lbl_80215020[];
extern u8 lbl_80215058[];
extern u8 lbl_80215090[];
extern u8 lbl_802150C8[];
extern u8 lbl_80215100[];
extern u8 lbl_80215138[];
extern u8 lbl_80215330[];
extern u8 lbl_80215368[];
void fn_800A28EC(GameEntity* entity, int a);
void fn_800A402C(GameEntity* entity);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800DD4C4(GameEntity* entity);

/* Per-frame update: gravity, conditional ground clamp, timed Game reset, per-kind handler */
void fn_800237F8(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    u32 kind;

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
        kind = *(u32*)&entity->kind90 & 0xFFFF0000;
        if (kind == 0x01010000) {
            if (entity->state92 <= 2) {
                goto lava;
            }
            if (player->transform.position.y + 100.0f < entity->referenceY) {
                goto lava;
            }
            goto clamp;
        }
        if (kind == 0x01090000) {
            if (entity->angle7B0 + 100.0f < entity->referenceY) {
                goto lava;
            }
            goto clamp;
        }
        if (kind != 0x01030000) {
            goto clamp;
        }
    lava:
        if ((entity->flags2FC & 0xFF000000) == 0x7F000000) {
            goto done;
        }
    clamp:
        if (entity->transform.position.y < entity->referenceY && !(entity->flags7A8 & 0x40)) {
            entity->value260 = entity->referenceY;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->transform.position.y = entity->referenceY;
            entity->state7E7 = 0;
        }
    done:
        if ((entity->value7C4 -= step) < 0.0f) {
            lbl_803381B0->value1BC8 = 0.0f;
            lbl_803381B0->value1BBC = 0.0f;
            lbl_803381B0->flagsA78 &= ~0x800000;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_80214F7C[entity->kind90](entity);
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
        fn_800DD9A0(entity, lbl_80215020);
        fn_800DD9A0(entity, lbl_80214FE8);
        fn_800DD9A0(entity, lbl_80215058);
        fn_800DD9A0(entity, lbl_80215090);
        fn_800DD9A0(entity, lbl_802150C8);
        fn_800DD9A0(entity, lbl_80215100);
        fn_800DD9A0(entity, lbl_80215138);
        fn_800DD9A0(entity, lbl_80215330);
        fn_800DD9A0(entity, lbl_80215368);
    }
    fn_800DD4C4(entity);
}
