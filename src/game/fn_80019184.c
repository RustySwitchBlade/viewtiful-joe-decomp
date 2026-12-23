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

GameEntity* fn_800A1DAC(int a, int type);
f32 fn_800E90A4(const GameVec3* a, const GameVec3* b);
/* The interleaved parameter order reproduces the original argument setup. */
int fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800A270C(GameEntity* entity, int amount);

/* Hit reaction: proximity to a partner entity, a respawn timer, then applied hits */
void fn_80019184(GameEntity* entity) {
    HitInfo* hit = (HitInfo*)((u8*)entity + 0x5E8);
    f32 step = lbl_803381B0->value52484;
    GameEntity* other;
    HitSource* source;
    u32 kind;

    if (entity->flag7D0 == 0 && (kind = *(u32*)&entity->kind90 & 0xFFFF0000) != 0x01080000) {
        if (kind == 0x010A0000) {
            if (hit->count102 != 0) {
                return;
            }
        } else {
            if (entity->state94 == 0xB3) {
                other = fn_800A1DAC(0, 0xE3);
            } else {
                other = fn_800A1DAC(0, 0x7D);
            }
            if (other != 0) {
                if (other->state91 == 1 &&
                    fn_800E90A4(&entity->transform.position, &other->transform.position) <= 144400.0f &&
                    entity->transform.position.y <= other->transform.position.y &&
                    entity->transform.position.y + 280.0f > other->transform.position.y) {
                    fn_800FE8C0(entity, 1, 0xA);
                    return;
                }
            } else if (entity->timerAC > 0.0f) {
                if ((entity->timerAC -= step) <= 0.0f) {
                    entity->timerAC = 0.0f;
                    if (entity->state94 == 0xB3) {
                        fn_800F47C8(0.0f, -1, 0x40007, 0xE3, 1, 0xFF, 0.0f, 10600.0f,
                                    entity->transform.position.z, 2, entity->group794);
                    } else {
                        fn_800F47C8(0.0f, -1, 0x40007, 0x7D, 1, 0xFF, 0.0f, 10600.0f,
                                    entity->transform.position.z, 2, entity->group794);
                    }
                }
            }
        }
    }
    if (hit->count102 == 0) {
        return;
    }
    source = hit->source;
    if (!(source->flags38 & 0x10000000)) {
        if ((lbl_803381B0->flagsAA4 & 0x40000000) && lbl_803381B0->value52453 != 0) {
            entity->value7D1++;
        } else {
            entity->value7D1 = 0;
        }
    }
    if (entity->timer7DC > 0.0f) {
        goto hurt;
    }
    kind = *(u32*)&entity->kind90 & 0xFFFF0000;
    if (kind == 0x02070000) {
        if (entity->state830 != 0xFF) {
            goto hurt;
        }
        goto knock;
    }
    if (entity->value7D1 > 5) {
        fn_800FE8C0(entity, 2, 7);
    } else if (kind == 0x01030000 || kind == 0x01040000 || kind == 0x01050000 || kind == 0x01060000 ||
               kind == 0x01070000 || kind == 0x01080000) {
        fn_800A270C(entity, 5);
    } else if (entity->flag7D0 != 0 && (entity->state830 == 0xFF || (source->flags38 & 0x10000000))) {
    knock:
        fn_800FE8C0(entity, 1, 0xD);
    } else {
    hurt:
        fn_800A270C(entity, 10);
        fn_800FE8C0(entity, 2, 0);
    }
    if (entity->valueFAC <= 0) {
        fn_800FE8C0(entity, 6, 0);
    }
}
