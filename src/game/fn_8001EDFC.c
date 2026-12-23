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
    s16 count102;
} HitInfo;

void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800A270C(GameEntity* entity, int amount);
void fn_800FA450(GameEntity* entity, int a);

/* Damage handling: applies hits from the hit block at 0x5E8 and pending Game damage */
void fn_8001EDFC(GameEntity* entity) {
    HitInfo* hit = (HitInfo*)((u8*)entity + 0x5E8);
    GameEntity* player = &lbl_802C6280;
    HitSource* source;
    u16 damage;

    if (entity->kind90 == 3) {
        return;
    }
    if ((s16)entity->value1050 > 0) {
        if (hit->count102 == 0) {
            return;
        }
        source = hit->source;
        if ((source->flags38 & 0x100200) == 0x100000) {
            fn_800FE8C0(entity, 2, 2);
            fn_800A270C(entity, 100);
            return;
        }
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0 &&
            (entity->flags7A8 & 0x1000)) {
            fn_800FA450(player, 3);
            fn_800FE8C0(entity, 2, 2);
            fn_800A270C(entity, 50);
            return;
        }
        if (entity->value105D == 1) {
            fn_800A270C(entity, 100);
            if (entity->valueFAC > 0) {
                return;
            }
            goto dead;
        }
        if (entity->state1041 == 1) {
            fn_800FE8C0(entity, 1, 2);
        }
        return;
    }
    damage = lbl_803381B0->value5246E;
    if (damage & 0x8000) {
        entity->valueFAC += (s16)damage;
        lbl_803381B0->value5246E = 0;
        if (entity->valueFAC <= 0) {
        dead:
            fn_800FE8C0(entity, 6, 0);
            return;
        }
    }
    if (hit->count102 == 0) {
        return;
    }
    source = hit->source;
    entity->flags7A8 &= ~0x100;
    if ((source->flags38 & 0x800) || entity->value7D7 != 0) {
        fn_800FE8C0(entity, 2, 2);
        if ((source->flags38 & 0x100200) == 0x100000) {
            fn_800A270C(entity, 50);
        } else {
            fn_800A270C(entity, 10);
        }
    } else {
        fn_800FE8C0(entity, 2, 0);
        fn_800A270C(entity, 10);
    }
    if (entity->valueFAC <= 0) {
        fn_800FE8C0(entity, 6, 0);
    }
}
