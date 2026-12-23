#include "game.h"
#include "game_math.h"

double fabs(double x);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
void PSVECScale(const GameVec3 *in, GameVec3 *out, f32 scale);
s32 fn_800DE9A4(GameVec3 *start, GameVec3 *end, GameVec3 *center, f32 radiusA, f32 radiusB, GameVec3 *hitA,
                GameVec3 *hitB, s32 mode);
f32 fn_800DEFE4(GameVec3 *point, GameVec3 *a, GameVec3 *b, GameVec3 *nearest, s32 mode);
s32 fn_800DF1AC(GameVec3 *from, GameVec3 *to, GameVec3 *point, s32 open);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);

/*
 * Intersects the lines a..b and c..d in the xz plane. Stores the point in hit with height 0 and returns 1, or returns 0
 * if the lines are parallel.
 */
s32 fn_800DEC64(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, GameVec3 *hit)
{
    f32 acX = c->x - a->x;
    f32 acZ = c->z - a->z;
    f32 abX = b->x - a->x;
    f32 abZ = b->z - a->z;
    f32 cdX = d->x - c->x;
    f32 cdZ = d->z - c->z;
    f32 det;
    f32 t;
    f32 x;
    f32 z;

    det = cdX * abZ - cdZ * abX;
    if (fabs(det) <= 1.1920929e-07f) {
        return 0;
    }
    t = (acZ * abX - acX * abZ) / det;
    x = c->x + cdX * t;
    z = c->z + cdZ * t;
    hit->x = x;
    hit->y = 0.0f;
    hit->z = z;
    return 1;
}

/*
 * Crosses the segment from..to with the edge edgeA..edgeB in the xz plane, the edge moved by radius towards from. If
 * fn_800DEC64 finds no crossing, tries the circles of that radius around the edge's two ends instead and returns 0
 * when both miss. Stores the point in out; returns 1 for a point on the edge, 2 for one on a circle, or 0 if the point
 * is off the edge or past the end of the segment.
 */
s32 fn_800DECF8(GameVec3 *edgeA, GameVec3 *edgeB, GameVec3 *from, GameVec3 *to, f32 radius, GameVec3 *out)
{
    GameVec3 hit;
    GameVec3 nearest;
    GameVec3 offset;
    GameVec3 a;
    GameVec3 b;
    GameVec3 cornerA;
    GameVec3 cornerB;
    GameVec3 start;
    GameVec3 end;
    GameVec3 hitB;
    GameVec3 *target;
    s32 onEdge;
    s32 onPath;
    s32 result;

    a = *edgeA;
    b = *edgeB;
    start = *from;
    end = *to;
    a.y = 0.0f;
    b.y = 0.0f;
    start.y = 0.0f;
    end.y = 0.0f;
    cornerA = a;
    cornerB = b;
    fn_800DEFE4(&start, &a, &b, &nearest, 1);
    PSVECSubtract(&nearest, &start, &offset);
    fn_800EA3D0(&offset, &offset);
    PSVECScale(&offset, &offset, radius);
    PSVECSubtract(&a, &offset, &a);
    PSVECSubtract(&b, &offset, &b);
    target = &end;
    if (start.x == end.x && start.z == end.z) {
        target = &nearest;
    }
    if (fn_800DEC64(&a, &b, &start, target, &hit) == 0) {
        if (fn_800DE9A4(&start, &end, &cornerA, 0.0f, radius, &hit, &hitB, 1) == 0 &&
            fn_800DE9A4(&start, &end, &cornerB, 0.0f, radius, &hit, &hitB, 1) == 0) {
            return 0;
        }
        onEdge = 2;
    } else {
        onEdge = fn_800DF1AC(&a, &b, &hit, 0);
    }
    if (start.x == end.x && start.z == end.z) {
        if (fn_800E90A4(&hit, &nearest) > fn_800E90A4(&start, &nearest)) {
            onPath = 1;
        } else {
            onPath = 0;
        }
    } else {
        onPath = fn_800DF1AC(&start, &end, &hit, 1);
    }
    /* Matching aid: the one-pass loop raises result's allocation priority over onPath's, so that it gets r3. */
    do {
        *out = hit;
        if (onEdge != 0 && onPath != 0) {
            result = onEdge;
        } else {
            result = 0;
        }
    } while (0);
    return result;
}
