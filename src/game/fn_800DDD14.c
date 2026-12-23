#include "game.h"
#include "game_math.h"

void PSVECScale(GameVec3 *, GameVec3 *, f32);
f32 sqrtf(f32);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
void fn_800DF13C(GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *);
f32 fn_800DF594(GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *);
s32 fn_800DEAA8(GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
s32 fn_800DECF8(GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, f32, GameVec3 *);

s32 fn_800DDD14(GameVec3 *a, GameVec3 *b, GameVec3 *push, f32 radiusA, f32 heightA, f32 radiusB, f32 heightB)
{
    GameVec3 d;
    f32 limit;
    f32 dist;

    d.x = 0.0f;
    d.y = a->y - b->y;
    d.z = 0.0f;
    limit = (heightA + heightB) * (heightA + heightB);
    dist = d.x * d.x + d.y * d.y + d.z * d.z;
    if (dist >= limit) {
        return 0;
    }
    d.x = a->x - b->x;
    d.y = 0.0f;
    d.z = a->z - b->z;
    limit = (radiusA + radiusB) * (radiusA + radiusB);
    dist = d.x * d.x + d.y * d.y + d.z * d.z;
    if (dist >= limit) {
        return 0;
    }
    dist = sqrtf(dist);
    limit = sqrtf(limit) - dist;
    fn_800EA3D0(&d, &d);
    PSVECScale(&d, &d, limit);
    push->x = d.x;
    push->y = d.y;
    push->z = d.z;
    return 1;
}

/*
 * Tests the segment from..to against the triangle a, b, c in the xz plane. Collects the points where the triangle's
 * edges cross the horizontal planes at the segment's lowest y - height and highest y + height, and the corners between
 * the two planes, then passes each pair of points with y set to 0 to fn_800DECF8 with the segment and radius, except
 * pairs for which fn_800DF594 is above 0 (none are skipped when from and to coincide). A segment that only moves in y
 * is first replaced by one against the triangle's normal. For the
 * first pair it accepts, stores the hit with y interpolated along the segment by z and returns its result; otherwise
 * returns 0.
 */
s32 fn_800DDE20(GameVec3 *from, GameVec3 *to, f32 radius, f32 height, GameVec3 *a, GameVec3 *b, GameVec3 *c,
                GameVec3 *out)
{
    GameVec3 start;
    GameVec3 end;
    GameVec3 hit;
    GameVec3 p0;
    GameVec3 p1;
    GameVec3 p2;
    GameVec3 points[12];
    GameVec3 normal;
    f32 low;
    f32 high;
    f32 max;
    f32 min;
    f32 dz;
    s16 count;
    s16 i;
    s16 j;
    s32 mode;
    s32 result;

    if (from->y < to->y) {
        high = to->y + height;
        low = from->y - height;
    } else {
        high = from->y + height;
        low = to->y - height;
    }
    max = -32000.0f;
    if (max < a->y) {
        max = a->y;
    }
    if (max < b->y) {
        max = b->y;
    }
    if (max < c->y) {
        max = c->y;
    }
    min = 32000.0f;
    if (min > a->y) {
        min = a->y;
    }
    if (min > b->y) {
        min = b->y;
    }
    if (min > c->y) {
        min = c->y;
    }
    if (high < min || low > max) {
        return 0;
    }
    p0.x = 0.0f;
    p0.z = 0.0f;
    p1.x = 0.0f;
    p1.z = 1.0f;
    p2.x = 1.0f;
    p2.z = 0.0f;
    p0.y = high;
    p1.y = high;
    p2.y = high;
    count = 0;
    if (fn_800DEAA8(a, b, &p0, &p1, &p2, &points[count], 0) == 1) {
        count++;
    }
    if (fn_800DEAA8(b, c, &p0, &p1, &p2, &points[count], 0) == 1) {
        count++;
    }
    if (fn_800DEAA8(c, a, &p0, &p1, &p2, &points[count], 0) == 1) {
        count++;
    }
    p0.y = low;
    p1.y = low;
    p2.y = low;
    if (fn_800DEAA8(a, b, &p0, &p1, &p2, &points[count], 0) == 1) {
        count++;
    }
    if (fn_800DEAA8(b, c, &p0, &p1, &p2, &points[count], 0) == 1) {
        count++;
    }
    if (fn_800DEAA8(c, a, &p0, &p1, &p2, &points[count], 0) == 1) {
        count++;
    }
    if (high >= a->y && low <= a->y) {
        points[count++] = *a;
    }
    if (high >= b->y && low <= b->y) {
        points[count++] = *b;
    }
    if (high >= c->y && low <= c->y) {
        points[count++] = *c;
    }
    for (i = 0; i < count; i++) {
        points[i].y = 0.0f;
    }
    start = *from;
    start.y = 0.0f;
    end = *to;
    end.y = 0.0f;
    mode = 0;
    if (fn_800E90A4(from, to) <= 1.1920928955078125e-07f) {
        mode = 1;
    }
    if (fn_800E90A4(&start, &end) <= 1.1920928955078125e-07f && from->y != to->y) {
        mode = 2;
    }
    if (mode == 2) {
        fn_800DF13C(a, b, c, &normal);
        end.x = start.x - normal.x;
        end.z = start.z - normal.z;
        mode = 0;
    }
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (mode != 1 && fn_800DF594(&start, &end, &points[i], &points[j]) > 0.0f) {
                continue;
            }
            result = fn_800DECF8(&points[i], &points[j], &start, &end, radius, &hit);
            if (result != 0) {
                dz = to->z - from->z;
                if (__builtin_fabs(dz) <= 1.1920928955078125e-07) {
                    dz = 1.0f;
                }
                hit.y = from->y + (to->y - from->y) / dz * (hit.z - from->z);
                *out = hit;
                return result;
            }
        }
    }
    return 0;
}
