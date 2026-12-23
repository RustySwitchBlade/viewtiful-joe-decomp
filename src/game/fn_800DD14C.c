#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef f32 Mtx34[3][4];

void PSMTXRotRad(Mtx34, char, f32);
void PSMTXMultVec(Mtx34, Vec3 *, Vec3 *);
void PSVECAdd(Vec3 *, Vec3 *, Vec3 *);
void fn_800DF928();
s32 fn_800DDBAC(s32, void *, void **, s16 *);
void fn_800DC5D8(s32, Vec3 *, Vec3 *, void *, u32, f32 *, void *, s32 **, s32, void *);

void fn_800DD14C(u8 *entity, Vec3 *offset, f32 *height, s32 *material, s32 skip)
{
    Vec3 point;
    Mtx34 m;
    s16 part;
    void *hit;
    f32 floor;
    void *object;
    s32 *face;
    s32 extra;
    PSMTXRotRad(m, 'y', AT(f32, entity, 0x1AC));
    PSMTXMultVec(m, offset, &point);
    PSVECAdd(&point, (Vec3 *)(entity + 0x19C), &point);
    if (skip == 0) fn_800DF928();
    fn_800DDBAC(3, entity, &hit, &part);
    fn_800DC5D8(entity[0x97], &point, &point, hit, 0xFF000000, &floor, &object, &face, 0, &extra);
    *height = floor;
    if (face != 0) *material = *face;
}
