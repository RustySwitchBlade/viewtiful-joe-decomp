#include "game.h"
#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_8021C3D4[];
extern u8 lbl_8021C2F4[];
void fn_8019C5C0(GameEntity* entity);
void fn_800A28EC(GameEntity* entity, int a);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);

/* Per-frame update: gravity, bounce at 50 above referenceY, per-kind handler */
void fn_80093E44(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    if (lbl_803381B0->flagsA70 & 0x8000000) {
        entity->value7EC = 0.0f;
        entity->flags7E8 = 0;
        entity->state7E7 = 0;
    }
    if (entity->flags7A8 & 0x80000000) {
        fn_8019C5C0(entity);
        return;
    }
    entity->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        entity->mode15B = 0;
    }
    if (entity->mode15B == 0) {
        if (entity->transform.position.y > entity->limit2E0) {
            entity->transform.position.y = entity->limit2E0;
        }
        if ((entity->value7EC -= step * 1.8f) < -20.0f) {
            entity->value7EC = -20.0f;
        }
        entity->transform.position.y += entity->value7EC * step;
        if (entity->transform.position.y <= entity->referenceY + 50.0f) {
            entity->value260 = entity->referenceY + 50.0f;
            entity->transform.position.y = entity->referenceY + 50.0f;
            entity->flags7E8 = 0;
            entity->state7E7 = 0;
            entity->value7EC /= -3.0f;
            if (entity->value7EC < 1.8f) {
                entity->value7EC = 0.0f;
            }
            entity->speed7F0 *= 0.5f;
            if (entity->speed7F0 < 0.0f) {
                entity->speed7F0 = 0.0f;
            }
        } else {
            fn_800FE808(entity, entity->speed7F0 * step, entity->transform.rotation.y);
        }
        if (entity->flagsA14 & 0x80000000) {
            return;
        }
        lbl_8021C3D4[entity->kind90](entity);
    } else if (entity->mode15B == 2) {
        fn_800A28EC(entity, 0);
    }
    if (entity->state91 != 1 && (entity->flags7A8 & 1)) {
        entity->transform.position.x = 0.0f;
    }
    if (!(entity->flagsA14 & 0x80000000) && entity->index9C == 0) {
        fn_800DD9A0(entity, lbl_8021C2F4);
    }
}
