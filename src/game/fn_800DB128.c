#include "game.h"

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    f32 radius;
    f32 height;
    u8 pad24[0x28 - 0x24];
    struct AreaEntity *entity;
    f32 (*matrix)[4];
    u8 pad30[0x34 - 0x30];
    struct AreaEntity *entity34;
    u32 mask38;
    s8 shape;
    u8 pad3D[0x58 - 0x3D];
    u32 mask58;
    u32 flags5C;
} Area;

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    Area *hits[16];
    Area *hitTargets[16];
    Area *damages[16];
    Area *damageSources[16];
    s16 hitCount;
    s16 damageCount;
} HitInfo;

typedef struct AreaEntity {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x178 - 0x90];
    u32 flags178;
    u8 pad17C[0x5E8 - 0x17C];
    HitInfo hit;
    u8 pad6EC[0x7A4 - 0x6EC];
    struct AreaEntity *owner;
} AreaEntity;

s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);
s32 fn_800DDCC4(GameVec3 *a, GameVec3 *b, f32 radiusA, f32 radiusB);
s32 fn_8018D884(AreaEntity *entity);
void PSMTXMultVec(f32 (*matrix)[4], GameVec3 *in, GameVec3 *out);

/*
 * Tests the active areas of list 0 against those of list 1, skipping pairs ruled out by their masks, flags or entities,
 * and records each overlap of two areas of shape 0 in the hit blocks of both entities, which hold 16. An overlap whose
 * list 0 area has mask38 & 2 is also recorded for lbl_802C6280. Matching aid: entityA and entityB are assigned again
 * where the original loads them again.
 */
void fn_800DB128(void)
{
    GameVec3 centerA;
    GameVec3 centerB;
    s16 countA;
    s16 countB;
    Area *areasA;
    Area *areasB;
    Area *a;
    Area *b;
    s16 n;
    s32 overlap;
    AreaEntity *entityA;
    AreaEntity *entityB;
    HitInfo *hit;

    fn_800DDBAC(0, NULL, &areasA, &countA);
    fn_800DDBAC(1, NULL, &areasB, &countB);
    for (n = 0, a = areasA; a < areasA + countA; a++, n++) {
        if (!(a->flags & 1)) {
            break;
        }
    }
    countA = n;
    for (n = 0, b = areasB; b < areasB + countB; b++, n++) {
        if (!(b->flags & 1)) {
            break;
        }
    }
    countB = n;

    for (a = areasA; a < areasA + countA; a++) {
        for (b = areasB; b < areasB + countB; b++) {
            if (!(a->flags & 1)) {
                continue;
            }
            if (!(b->flags & 1)) {
                continue;
            }
            if (!((a->mask38 & 0xF) & b->mask58)) {
                continue;
            }
            if ((lbl_803381B0->flagsA70 & 0x8000000) && !(b->entity->flags178 & 0x10000)) {
                continue;
            }
            if (!(a->mask38 & 0x8000)) {
                if (a->entity == b->entity) {
                    continue;
                }
                if (a->entity->owner != NULL && a->entity->owner == b->entity) {
                    continue;
                }
            }
            if ((a->mask38 & 0x20000) && (b->mask38 & 0x20000)) {
                continue;
            }
            entityB = b->entity;
            if (!(entityB->flags8C & 0x20000)) {
                continue;
            }
            if (fn_8018D884(entityB)) {
                continue;
            }
            entityA = a->entity;
            if (!(entityA->flags8C & 1)) {
                continue;
            }
            entityB = b->entity;
            if (!(entityB->flags8C & 1)) {
                continue;
            }
            PSMTXMultVec(a->matrix, &a->center, &centerA);
            PSMTXMultVec(b->matrix, &b->center, &centerB);
            if ((a->flags5C & 0x800) && b->entity != NULL && a->entity34 != b->entity) {
                continue;
            }
            overlap = 0;
            if (a->shape == 0 && b->shape == 0) {
                overlap = fn_800DDCC4(&centerA, &centerB, a->radius, b->radius);
            }
            if (!overlap) {
                continue;
            }
            entityA = a->entity;
            if (entityA->hit.hitCount >= 16) {
                continue;
            }
            entityB = b->entity;
            if (entityB->hit.damageCount < 16) {
                hit = &entityA->hit;
                hit->hits[hit->hitCount] = a;
                hit->hitTargets[hit->hitCount] = b;
                hit->hitCount++;
                entityB = b->entity;
                hit = &entityB->hit;
                hit->damages[hit->damageCount] = b;
                hit->damageSources[hit->damageCount] = a;
                hit->damageCount++;
                if ((a->mask38 & 2) && entityA != (AreaEntity *)&lbl_802C6280) {
                    hit = &((AreaEntity *)&lbl_802C6280)->hit;
                    hit->hits[hit->hitCount] = a;
                    hit->hitTargets[hit->hitCount] = b;
                    hit->hitCount++;
                }
            }
        }
    }
}
