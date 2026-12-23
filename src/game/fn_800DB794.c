#include "game.h"

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    f32 radius;
    f32 height;
    u8 pad24[0x38 - 0x24];
    u32 mask38;
    s8 shape;
    u8 pad3D[0x40 - 0x3D];
    GameVec3 position;
    GameVec3 position4C;
    u32 mask58;
    u8 pad5C[0x60 - 0x5C];
} Area;

s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);
s32 fn_800DDD14(GameVec3 *a, GameVec3 *b, GameVec3 *push, f32 radiusA, f32 heightA, f32 radiusB, f32 heightB);
f32 fn_800E90EC(GameVec3 *a, GameVec3 *b);
f32 sqrtf(f32 value);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void PSVECScale(const GameVec3 *in, GameVec3 *out, f32 scale);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void fn_800DBCE8(GameEntity *entity, GameEntity *other, Area *area, Area *otherArea, GameVec3 *hit, GameVec3 *from);

/*
 * Pushes two entities apart where their kind 4 areas overlap. Tests each pair of active areas of shape 1 whose masks
 * meet and splits the push from fn_800DDD14, in the xz plane, by the squared xz distance of each area from its
 * position4C. If only one entity has flags8C bit 0x10000 set, the other one takes the whole push. If neither has it,
 * both new points also move by the average of the reversed pushes, weighted by value2E8. fn_800DBCE8 applies the result.
 */
void fn_800DB794(GameEntity *a, GameEntity *b)
{
    GameVec3 posA;
    GameVec3 posB;
    GameVec3 newA;
    GameVec3 newB;
    GameVec3 push;
    GameVec3 deltaA;
    GameVec3 deltaB;
    GameVec3 average;
    GameVec3 scaledA;
    GameVec3 scaledB;
    GameVec3 sum;
    GameVec3 dirA;
    GameVec3 dirB;
    GameVec3 fromA;
    GameVec3 fromB;
    s16 countA;
    s16 countB;
    Area *areasA;
    Area *areasB;
    Area *areaA;
    Area *areaB;
    f32 shareA;
    f32 shareB;
    f32 total;

    fn_800DDBAC(4, a, &areasA, &countA);
    fn_800DDBAC(4, b, &areasB, &countB);
    for (areaA = areasA; areaA < areasA + countA; areaA++) {
        if (areaA->flags & 1) {
            for (areaB = areasB; areaB < areasB + countB; areaB++) {
                if (areaB->flags & 1) {
                    posA = areaA->position;
                    posB = areaB->position;
                    if (((areaA->mask38 & 0xF) & areaB->mask58) && ((areaB->mask38 & 0xF) & areaA->mask58) &&
                        areaA->shape == 1 && areaB->shape == 1 &&
                        fn_800DDD14(&posA, &posB, &push, areaA->radius, areaA->height, areaB->radius,
                                    areaB->height) != 0) {
                        posA.y = 0.0f;
                        posB.y = 0.0f;
                        push.y = 0.0f;
                        fromA = a->transform.position;
                        fromB = b->transform.position;
                        shareA = fn_800E90EC(&areaA->position4C, &areaA->position);
                        shareB = fn_800E90EC(&areaB->position4C, &areaB->position);
                        total = shareA + shareB;
                        if (posA.x == posB.x && posA.z == posB.z) {
                            shareA = 0.5f;
                            shareB = 0.5f;
                            dirA.x = 1.0f;
                            dirA.y = 0.0f;
                            dirA.z = 1.0f;
                            dirB.x = -1.0f;
                            dirB.y = 0.0f;
                            dirB.z = -1.0f;
                        } else if (total <= 1.1920928955078125e-07f) {
                            shareA = 0.5f;
                            shareB = 0.5f;
                            PSVECSubtract(&posA, &posB, &dirA);
                            PSVECSubtract(&posB, &posA, &dirB);
                        } else {
                            shareA = shareA / total;
                            shareB = shareB / total;
                            PSVECSubtract(&posA, &posB, &dirA);
                            PSVECSubtract(&posB, &posA, &dirB);
                        }
                        if ((a->flags8C & 0x10000) && !(b->flags8C & 0x10000)) {
                            shareB += shareA;
                            shareA = 0.0f;
                            dirA.x = 0.0f;
                            dirA.y = 0.0f;
                            dirA.z = 0.0f;
                        }
                        if (!(a->flags8C & 0x10000) && (b->flags8C & 0x10000)) {
                            shareA += shareB;
                            shareB = 0.0f;
                            dirB.x = 0.0f;
                            dirB.y = 0.0f;
                            dirB.z = 0.0f;
                        }
                        total = sqrtf(push.x * push.x + push.y * push.y + push.z * push.z);
                        dirA.y = 0.0f;
                        dirB.y = 0.0f;
                        fn_800EA3D0(&dirA, &dirA);
                        fn_800EA3D0(&dirB, &dirB);
                        PSVECScale(&dirA, &dirA, total * shareA);
                        PSVECScale(&dirB, &dirB, total * shareB);
                        PSVECAdd(&posA, &dirA, &newA);
                        PSVECAdd(&posB, &dirB, &newB);
                        if (!(a->flags8C & 0x10000) && !(b->flags8C & 0x10000)) {
                            PSVECSubtract(&posA, &newA, &deltaA);
                            PSVECSubtract(&posB, &newB, &deltaB);
                            PSVECScale(&deltaA, &scaledA, a->value2E8);
                            PSVECScale(&deltaB, &scaledB, b->value2E8);
                            PSVECAdd(&scaledA, &scaledB, &sum);
                            average.x = sum.x / (a->value2E8 + b->value2E8);
                            average.y = sum.y / (a->value2E8 + b->value2E8);
                            average.z = sum.z / (a->value2E8 + b->value2E8);
                            posA.x = newA.x + average.x;
                            posA.z = newA.z + average.z;
                            posB.x = newB.x + average.x;
                            posB.z = newB.z + average.z;
                        } else {
                            posA = newA;
                            posB = newB;
                        }
                        fn_800DBCE8(a, b, areaA, areaB, &posA, &fromA);
                        fn_800DBCE8(b, a, areaB, areaA, &posB, &fromB);
                    }
                }
            }
        }
    }
}
