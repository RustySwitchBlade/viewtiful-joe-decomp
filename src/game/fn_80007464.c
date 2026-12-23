#include "game.h"

/* One node of a path (see fn_80007034). */
typedef struct PathNode {
    GameVec3 position;
    s8 prev[4];
    s8 next[4];
    s8 prevIndex;
    s8 nextIndex;
    u8 steps;
    u8 pad17;
    u8 pad18[0x1C - 0x18];
} PathNode;

typedef struct PathPoint {
    GameVec3 position;
    f32 distance;
} PathPoint;

typedef struct PathWork {
    s32 value0;
    s32 nodeCount;
    PathNode *nodes;
    s32 pointCount;
    PathPoint *points;
    PathNode nodeData[1];
} PathWork;

f32 sqrtf(f32 x);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *ab);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *ab);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
void fn_800E9D5C(const GameVec3 *a, const GameVec3 *b, GameVec3 *output, f32 distance);
void fn_800E9DD0(const GameVec3 *previous, const GameVec3 *start, const GameVec3 *end, const GameVec3 *next,
                 GameVec3 *output, f32 t, f32 tension);

/* Writes steps + 1 points of the curve from node to next into out. A missing neighbour (negative index) is replaced by
   the mirror image of the segment, and a neighbour more than twice as far away as the other is pulled in. The heights
   are then replaced by a linear ramp along the curve's length in x and z. */
void fn_80007464(s32 prev, s32 node, s32 next, s32 afterNext, GameVec3 *out, PathWork *path, s32 steps)
{
    GameVec3 p0 = path->nodes[prev].position;
    GameVec3 p1 = path->nodes[node].position;
    GameVec3 p2 = path->nodes[next].position;
    GameVec3 p3 = path->nodes[afterNext].position;
    f32 tension = 0.0f;
    f32 d0;
    f32 d1;
    f32 rise;
    f32 total;
    f32 length;
    s16 i;

    if (prev < 0) {
        PSVECSubtract(&p1, &p2, &p0);
        PSVECAdd(&p1, &p0, &p0);
    }
    if (afterNext < 0) {
        PSVECSubtract(&p2, &p1, &p3);
        PSVECAdd(&p2, &p3, &p3);
    }

    d0 = sqrtf(fn_800E90A4(&p0, &p1));
    d1 = sqrtf(fn_800E90A4(&p3, &p2));
    if (d0 > d1 && d0 > d1 * 2.0f) {
        fn_800E9D5C(&p1, &p0, &p0, d1);
    }
    if (d0 < d1 && d1 > d0 * 2.0f) {
        fn_800E9D5C(&p2, &p3, &p3, d0);
    }

    for (i = 0; i <= steps; i++) {
        fn_800E9DD0(&p0, &p1, &p2, &p3, &out[i], (f32)i / (f32)steps, tension);
    }

    rise = p2.y - p1.y;
    out[0].y = p1.y;
    total = 0.0f;
    for (i = 0; i < steps; i++) {
        total += sqrtf(fn_800E90EC(&out[i + 1], &out[i]));
    }
    length = 0.0f;
    for (i = 0; i < steps; i++) {
        length += sqrtf(fn_800E90EC(&out[i + 1], &out[i]));
        out[i + 1].y = rise * (length / total) + p1.y;
    }
}
