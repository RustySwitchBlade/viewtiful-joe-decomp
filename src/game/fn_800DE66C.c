#include "game.h"
#include "game_math.h"

f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 sqrtf(f32);

/* Intersects the line through start and end with the sphere of radius radiusA + radiusB around center. Stores both
 * points and returns how many were counted under mode (0 if the line misses the sphere). */
s16 fn_800DE66C(GameVec3 *start, GameVec3 *end, GameVec3 *center, GameVec3 *hitA, GameVec3 *hitB, s32 mode,
                f32 radiusA, f32 radiusB)
{
    GameVec3 d;
    f32 ox, oy, oz;
    f32 radius;
    f32 a, b, c, disc;
    f32 tA, tB;
    f32 distA, distB;
    s16 count;
    s32 onlyB;

    d.x = end->x - start->x;
    d.y = end->y - start->y;
    d.z = end->z - start->z;
    fn_800EA3D0(&d, &d);
    radius = radiusB + radiusA;
    ox = start->x - center->x;
    oy = start->y - center->y;
    oz = start->z - center->z;
    a = d.x * d.x + d.y * d.y + d.z * d.z;
    b = 2.0f * (d.x * ox + d.y * oy + d.z * oz);
    c = ox * ox + oy * oy + oz * oz - radius * radius;
    disc = b * b - 4.0f * a * c;
    if (disc < 0.0f) {
        return 0;
    }
    count = 0;
    tA = (-b - sqrtf(disc)) * 0.5f * a;
    hitA->x = start->x + d.x * tA;
    hitA->y = start->y + d.y * tA;
    hitA->z = start->z + d.z * tA;
    tB = (-b + sqrtf(disc)) * 0.5f * a;
    hitB->x = start->x + d.x * tB;
    hitB->y = start->y + d.y * tB;
    hitB->z = start->z + d.z * tB;
    onlyB = 0;
    if (mode == 0 && (tA < 0.0f || tA > 1.0f)) {
        count = 1;
    }
    if (mode == 1) {
        count++;
    }
    if (mode == 2 && tA > 1.0f) {
        count++;
    }
    /* As in the original: tA is never greater than tB, so the second point is not counted. */
    if (tA - tB >= 1.1920928955078125e-7f) {
        if (mode == 0 && (tB < 0.0f || tA > 1.0f)) {
            count++;
            onlyB = 1;
        }
        if (mode == 1) {
            count++;
            onlyB = 1;
        }
        if (mode == 2 && tB > 1.0f) {
            count++;
            onlyB = 1;
        }
    }
    if (count == 1 && onlyB == 1) {
        *hitA = *hitB;
    }
    distA = fn_800E90A4(start, hitA);
    distB = fn_800E90A4(start, hitB);
    if (count == 2 && distA > distB) {
        d = *hitB;
        *hitB = *hitA;
        *hitA = d;
    }
    return count;
}
