#include "game.h"
#include "game_math.h"

double fabs(double x);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
f32 PSVECDotProduct(const GameVec3 *a, const GameVec3 *b);
s16 fn_800DE66C(GameVec3 *start, GameVec3 *end, GameVec3 *center, GameVec3 *hitA, GameVec3 *hitB, s32 mode,
                f32 radiusA, f32 radiusB);
s32 fn_800DEAA8(GameVec3 *start, GameVec3 *end, GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *hit, s32 open);
s32 fn_800DEB10(GameVec3 *start, GameVec3 *end, GameVec3 *point, GameVec3 *normal, GameVec3 *hit, s32 open);
void fn_800DF13C(GameVec3 *origin, GameVec3 *a, GameVec3 *b, GameVec3 *out);
s32 fn_800DF608(GameVec3 *point, GameVec3 *a, GameVec3 *b, GameVec3 *c);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);

/* fn_800DE66C with all heights taken as 0: intersects the line with a circle in the XZ plane. */
s16 fn_800DE9A4(GameVec3 *start, GameVec3 *end, GameVec3 *center, GameVec3 *hitA, GameVec3 *hitB, s32 mode,
                f32 radiusA, f32 radiusB)
{
    GameVec3 a, b, c;
    s16 count;

    a.x = start->x;
    a.y = 0.0f;
    a.z = start->z;
    b.x = end->x;
    b.y = 0.0f;
    b.z = end->z;
    c.x = center->x;
    c.y = 0.0f;
    c.z = center->z;
    count = fn_800DE66C(&a, &b, &c, hitA, hitB, mode, radiusA, radiusB);
    hitA->y = 0.0f;
    hitB->y = 0.0f;
    return count;
}

/* Crosses the line with the plane of the triangle a, b, c and returns whether fn_800DF608 accepts the point. */
s32 fn_800DEA40(GameVec3 *start, GameVec3 *end, GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *hit, s32 open)
{
    if (!fn_800DEAA8(start, end, a, b, c, hit, open)) {
        return 0;
    }
    if (fn_800DF608(hit, a, b, c) == 0) {
        return 0;
    }
    return 1;
}

/* fn_800DEB10 for the plane through a, b and c. */
s32 fn_800DEAA8(GameVec3 *start, GameVec3 *end, GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *hit, s32 open)
{
    GameVec3 normal;

    fn_800DF13C(a, b, c, &normal);
    return fn_800DEB10(start, end, a, &normal, hit, open);
}

/*
 * Crosses the line start..end with the plane through point and stores the crossing in hit. Returns 0 if start and end
 * coincide, if the line is parallel to the plane or, unless open is set, if the crossing is outside the segment;
 * 2 if it is exactly at one of the ends, else 1.
 */
s32 fn_800DEB10(GameVec3 *start, GameVec3 *end, GameVec3 *point, GameVec3 *normal, GameVec3 *hit, s32 open)
{
    GameVec3 toPoint;
    GameVec3 toEnd;
    f32 distance;
    f32 length;
    f32 t;

    if (fn_800E90A4(end, start) <= 1.1920929e-07f) {
        return 0;
    }
    PSVECSubtract(point, start, &toPoint);
    PSVECSubtract(end, start, &toEnd);
    distance = PSVECDotProduct(&toPoint, normal);
    length = PSVECDotProduct(&toEnd, normal);
    if (fabs(length) <= 1.1920929e-07f) {
        return 0;
    }
    t = distance / length;
    if (open == 0 && (t < 0.0f || t > 1.0f)) {
        return 0;
    }
    hit->x = start->x + toEnd.x * t;
    hit->y = start->y + toEnd.y * t;
    hit->z = start->z + toEnd.z * t;
    if (t == 0.0f || t == 1.0f) {
        return 2;
    }
    return 1;
}
