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

typedef struct PathGame {
    u8 pad0[0xA8C];
    u32 flagsA8C;
    u8 padA90[0xC90 - 0xA90];
    PathWork *path;
    u8 padC94;
    s8 firstNode;
    s8 lastNode;
    u8 padC97[0xC9C - 0xC97];
    f32 period;
} PathGame;

#define GAME ((PathGame *)lbl_803381B0)

f32 sqrtf(f32 x);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
void fn_80007464(s32 prev, s32 node, s32 next, s32 afterNext, GameVec3 *out, PathWork *path, s32 steps);

/* Builds the point list of the path from node 0, with the distance of every point from the start. If the last node leads
   back to node 0, flag 0x40000000 is set and the list ends when the walk returns there. */
void fn_80006DD8(PathPoint *points)
{
    GameVec3 samples[101];
    PathWork *path = GAME->path;
    s32 loopNode = 0;
    s32 steps = 10;
    s32 node;
    s32 next;
    s32 prev;
    s32 afterNext;
    s32 i;
    s16 count;
    f32 distance;

    path->points = points;
    path->nodes = path->nodeData;
    path->pointCount = 0;
    GAME->firstNode = 0;
    GAME->flagsA8C &= ~0x40000000;
    node = (s8)(path->nodeCount - 1);
    next = path->nodes[node].next[path->nodes[node].nextIndex];
    if (next == 0) {
        GAME->flagsA8C |= 0x40000000;
        loopNode = next;
    }

    node = GAME->firstNode;
    count = 0;
    while (1) {
        next = path->nodes[node].next[path->nodes[node].nextIndex];
        prev = path->nodes[node].prev[path->nodes[node].prevIndex];
        afterNext = path->nodes[next].next[path->nodes[next].nextIndex];
        if (next == -1) {
            break;
        }
        steps = path->nodes[node].steps;
        fn_80007464(prev, node, next, afterNext, samples, path, steps);
        for (i = 0; i < steps; i++) {
            path->points[path->pointCount].position = samples[i];
            path->pointCount++;
        }
        if ((GAME->flagsA8C & 0x40000000) && loopNode == next) {
            break;
        }
        count++;
        if (count >= path->nodeCount) {
            return;
        }
        node = next;
    }
    /* As in the original, samples is still unset here if node 0 has no next node. */
    path->points[path->pointCount].position = samples[steps];
    path->pointCount++;
    GAME->lastNode = node;

    distance = 0.0f;
    path->points[0].distance = distance;
    for (i = 1; i < path->pointCount; i++) {
        distance = path->points[i].distance = sqrtf(fn_800E90EC(&path->points[i - 1].position, &path->points[i].position)) + distance;
    }
    GAME->period = distance;
}
