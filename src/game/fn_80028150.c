#include "game.h"
#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_802155F8[];
extern u8 lbl_80216318[];
extern u8 lbl_802162E0[];
extern u8 lbl_802163C0[];
extern u8 lbl_802163F8[];
extern u8 lbl_80216388[];
extern u8 lbl_80216468[];
extern u8 lbl_80216430[];
void fn_800A28EC(GameEntity* entity, int a);
void fn_800A26D0(GameEntity* entity);
void fn_8019C444(void* handle);
void fn_8019C5C0(GameEntity* entity);
/* The interleaved parameter order reproduces the original argument setup. */
GameEntity* fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800DD4C4(GameEntity* entity);
void fn_800A0A24(GameEntity* entity, int a);

/* Per-frame update: gravity, ground clamp, per-kind handler, shadow effect, hit shapes by frame */
void fn_80028150(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    GameEntity* shadow;
    GameEntity* handle;
    u32 kind;
    u32 animFrame;

    entity->value100 = lbl_803381B0->value52478;
    if (lbl_803381B0->value52430 == 0) {
        entity->mode15B = 0;
    }
    if (entity->mode15B == 0) {
        if (entity->transform.position.y > entity->limit2E0) {
            entity->transform.position.y = entity->limit2E0;
            entity->value260 = entity->limit2E0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000) && !(entity->flags7A8 & 0x20)) {
            if ((entity->value7EC -= frame * 1.8f) < -22.0f) {
                entity->value7EC = -22.0f;
            }
            entity->transform.position.y += entity->value7EC * frame;
        }
        if (!(entity->flags7A8 & 0x40) && entity->transform.position.y < entity->referenceY) {
            entity->value260 = entity->referenceY;
            entity->transform.position.y = entity->referenceY;
            entity->flags7E8 = 0;
            entity->value7EC = 0.0f;
            entity->speed7F0 = 0.0f;
            entity->state7E7 = 0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_802155F8[entity->kind90](entity);
        } else {
            entity->state830 = 0;
        }
        if (entity->flags7A8 & 1) {
            entity->transform.position.x = 0.0f;
        }
    } else if (entity->mode15B == 2) {
        fn_800A28EC(entity, 0);
    }
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->flagsD8 |= 0x100;
        } else {
            entity->flagsD8 &= ~0x100;
        }
    }
    if (entity->flags7A8 & 0x80000000) {
        fn_800A26D0(entity);
        fn_8019C444(entity->handleB28);
        fn_8019C5C0(entity);
        return;
    }
    if (entity->link1070 == NULL) {
        if (lbl_803381B0->value5244E != 0) {
            shadow = fn_800F47C8(0.0f, -1, 7, 1, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, entity->group794);
            if (shadow != NULL) {
                fn_800EA618((u8*)shadow + 0x250, entity, 4);
                shadow->transform.position.y = -1.0f;
                shadow->transform.position.z = 2.8f;
                *((u8*)shadow + 0x275) = 0x80;
                *((u8*)shadow + 0x276) = 0x80;
                entity->link1070 = shadow;
            }
        } else {
            goto clear;
        }
    } else if (lbl_803381B0->value5244E == 0) {
    clear:
        entity->link1070 = NULL;
    }
    if (entity->state95 == 0) {
        handle = (GameEntity*)entity->handleB28;
        if (entity->flags8C & 0x10) {
            handle->flags8C = (handle->flags8C & ~0x100) | 0x10;
        } else {
            handle->flags8C = (handle->flags8C | 0x100) & ~0x10;
        }
        handle->alpha277 = entity->alpha277;
    }
    if (!(entity->flags7A8 & 0x10)) {
        kind = *(u32*)&entity->kind90 & 0xFFFF0000;
        if (kind == 0x01050000 || kind == 0x010A0000) {
            fn_800DD9A0(entity, lbl_80216318);
        } else {
            fn_800DD9A0(entity, lbl_802162E0);
            fn_800DD9A0(entity, lbl_802163C0);
            fn_800DD9A0(entity, lbl_802163F8);
        }
        if ((*(u32*)&entity->kind90 & 0xFFFF0000) != 0x01060000) {
            fn_800DD9A0(entity, lbl_80216388);
            if ((*(u32*)&entity->kind90 & 0xFFFF0000) == 0x01010000) {
                animFrame = entity->valueF4;
                if (animFrame >= 0xC && animFrame <= 0x1E) {
                    fn_800DD9A0(entity, lbl_80216468);
                }
                if ((animFrame >= 0x23 && animFrame <= 0x46) || animFrame <= 9) {
                    fn_800DD9A0(entity, lbl_80216430);
                }
            } else {
                fn_800DD9A0(entity, lbl_80216468);
                fn_800DD9A0(entity, lbl_80216430);
            }
        }
    }
    fn_800DD4C4(entity);
    fn_800A0A24(entity, 2);
}
