#include "game.h"
#include "game_entity.h"

typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
} HitSource;

typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource* source;
    u8 padC4[0x102 - 0xC4];
    u16 count102;
} HitInfo;

void fn_8019CAC0(void* object);
void fn_8019C5C0(GameEntity* entity);
void fn_800A270C(GameEntity* entity, int amount);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_8018D940(GameEntity* entity, int a, int b);

/* Damage handling while the linked helper at link1074 is alive */
void fn_800285F4(GameEntity* entity) {
    u8 mode = entity->state95;
    HitInfo* hit = (HitInfo*)((u8*)entity + 0x5E8);
    GameEntity* link;
    HitSource* source;
    u16 damage;

    if (mode != 0) {
        return;
    }
    damage = lbl_803381B0->value5246E;
    if (damage & 0x8000) {
        entity->valueFAC += (s16)damage;
        lbl_803381B0->value5246E = mode;
        if (entity->valueFAC <= 0) {
            entity->valueFAC = 1;
        }
    }
    link = entity->link1074;
    if (link != NULL && ((s32)link->flags7A8 < 0 || link->kind90 == 3)) {
        entity->valueA18 = 2;
        entity->flags8C |= 0x8004;
        entity->flags7A8 &= ~0x10;
        if (link->objectFE0 != NULL) {
            fn_8019CAC0(link->objectFE0);
            entity->link1074->objectFE0 = NULL;
        }
        fn_8019C5C0(entity->link1074);
        entity->link1074 = NULL;
        if (entity->flagsA24 & 1) {
            fn_800A270C(entity, 150);
        } else {
            fn_800A270C(entity, 50);
        }
        if (entity->valueFAC <= 0) {
            fn_800FE8C0(entity, 3, 0);
        } else {
            fn_800FE8C0(entity, 2, 7);
        }
        return;
    }
    if (hit->count102 != 0 && (entity->flagsA24 & 2)) {
        fn_80129E1C(entity, 0x1D, 0);
        entity->mode15B = 0;
        entity->flagsA24 &= ~2;
        fn_800FE8C0(entity, 1, 1);
        return;
    }
    if (entity->state830 != 0xFF && (s16)hit->count102 != 0) {
        source = hit->source;
        if (source->flags38 & 0x200) {
            fn_800A270C(entity, 15);
            fn_800FE8C0(entity, 2, 0);
        } else {
            fn_800A270C(entity, 15);
        }
        if (source->flags38 & 0x100) {
            fn_8018D940(entity, 0, 0);
            fn_800FE8C0(entity, 2, 8);
        }
        entity->state830 = 0;
        if (entity->valueFAC <= 0) {
            fn_800FE8C0(entity, 3, 0);
        }
    }
}
