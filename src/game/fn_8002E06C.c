#include "game.h"
#include "game_entity.h"

typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
    u8 pad3C[0x5C - 0x3C];
    u32 flags5C;
} HitSource;

typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource* source;
    u8 padC4[0x102 - 0xC4];
    s16 count102;
} HitInfo;

extern s32 lbl_802C738C[];
void fn_800A270C(GameEntity* entity, int amount);
void fn_80032268(GameEntity* entity);
void fn_80031868(GameEntity* entity, f32 value);
void fn_8002DDA0(GameEntity* entity, int a, int b);
void fn_800FE8C0(GameEntity* entity, int a, int b);

/* Boss damage handling: shield breaks, guard meter at 9DC, saved-state restore */
void fn_8002E06C(GameEntity* entity) {
    HitInfo* hit = (HitInfo*)((u8*)entity + 0x5E8);
    HitSource* source;
    u32 game;

    if (entity->kind90 == 3 || hit->count102 == 0) {
        return;
    }
    source = hit->source;
    if (entity->flags9B6 & 1) {
        if (!(source->flags38 & 0x200) && lbl_802C738C[0] != 0) {
            fn_800A270C(entity, 50);
            fn_80032268(entity);
            fn_80031868(entity, 1000.0f);
            fn_8002DDA0(entity, 2, 0);
            return;
        }
        if (entity->flags9B6 & 1) {
            entity->state830 = 0xFF;
        }
    }
    if (entity->state830 == 0xFF) {
        entity->kind90 = ((u8*)entity)[0xFA8];
        entity->state91 = ((u8*)entity)[0xFA9];
        entity->state92 = ((u8*)entity)[0xFAA];
        entity->state93 = ((u8*)entity)[0xFAB];
        return;
    }
    fn_80031868(entity, 0.0f);
    entity->flags7A8 &= ~0x20;
    if (entity->flags9B6 & 2) {
        if (hit->source->flags38 & 0x100) {
            entity->value9DC -= 5.0f;
        } else {
            game = lbl_803381B0->flagsAA4;
            if ((game & 0x41000000) == 0x41000000) {
                entity->value9DC -= 2.0f;
            } else if (game & 0x40000000) {
                entity->value9DC -= 1.5f;
            } else if (game & 0x01000000) {
                entity->value9DC -= 1.5f;
            } else if (game & 0x08000000) {
                entity->value9DC -= 0.7f;
            } else {
                entity->value9DC -= 1.0f;
            }
        }
        if (entity->value9DC < 6.0f && !(entity->flags9B6 & 0x80)) {
            entity->flags9B6 |= 0x80;
            fn_8002DDA0(entity, 1, 0xE);
            return;
        }
        fn_8002DDA0(entity, 1, 0xC);
        return;
    }
    if (hit->source->flags5C & 4) {
        entity->state830 = 0xFF;
        fn_800FE8C0(entity, 1, 2);
        return;
    }
    if ((s16)entity->value1050 == 0) {
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            fn_8002DDA0(entity, 2, 3);
        } else {
            fn_8002DDA0(entity, 2, 0);
        }
        if (entity->flags9B6 & 0x10) {
            fn_800A270C(entity, 10);
        } else {
            fn_800A270C(entity, 5);
        }
    } else {
        fn_800A270C(entity, 5);
    }
    if (entity->valueFAC <= 0) {
        fn_8002DDA0(entity, 3, 0);
    }
}
