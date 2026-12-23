#include "game.h"

/* A point of a path and its distance along the path. */
typedef struct {
    GameVec3 position;
    f32 distance;
} PathPoint;

/* The part of the path that fn_800D81CC fills in and this function reads. */
typedef struct {
    u8 pad0[0xC];
    s32 count;
    PathPoint *points;
} Path;

/* The part of the game state read here. */
typedef struct {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0xA8C - 0xA74];
    u32 flagsA8C;
    u8 padA90[0xC90 - 0xA90];
    Path *path;
    u8 padC94[0xC9C - 0xC94];
    f32 period;
} GameView;

#define GAME ((GameView *)lbl_803381B0)

void fn_800D81CC(s32 group);
f32 fn_800E91BC(const GameVec3 *a, const GameVec3 *b);
void fn_800EA3D0(GameVec3 *input, GameVec3 *output);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *ab);
void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *a_b);
void PSVECScale(const GameVec3 *src, GameVec3 *dst, f32 scale);

/*
 * Finds the position at a distance along the current path, between the two points around it. With flag 0x40000000 the
 * distance first wraps to the period. outPosition gets the position, outRotation the angle fn_800E91BC gives from it
 * to a neighbouring point (in y; x and z are 0) and outOffset the vector to that point: the next one, or the last but
 * one when the distance is past the end.
 */
void fn_80006A60(s8 group, f32 distance, GameVec3 *outPosition, GameVec3 *outRotation, GameVec3 *outOffset)
{
    Path *path = GAME->path;
    GameVec3 direction;
    GameVec3 position;
    GameVec3 target;
    int i;

    if (GAME->flagsA8C & 0x40000000) {
        while (distance < 0.0f) {
            distance += GAME->period;
        }
        while (distance >= GAME->period) {
            distance -= GAME->period;
        }
    } else if (group != -1 && (GAME->flagsA70 & 0x100000)) {
        fn_800D81CC(group);
    }

    if (distance < path->points[0].distance) {
        position = path->points[0].position;
        target = path->points[1].position;
    } else {
        for (i = 0; i < path->count; i++) {
            if (distance <= path->points[i].distance) {
                break;
            }
        }
        if (i >= path->count) {
            position = path->points[path->count - 1].position;
            target = path->points[path->count - 2].position;
        } else if (distance == path->points[i].distance) {
            position = path->points[i].position;
            target = path->points[i + 1].position;
        } else {
            GameVec3 next;
            GameVec3 previous;

            /* y comes from the direction between the points, x and z from the same direction without its y. */
            next = path->points[i].position;
            previous = path->points[i - 1].position;
            PSVECSubtract(&next, &previous, &direction);
            fn_800EA3D0(&direction, &direction);
            PSVECScale(&direction, &direction, distance - path->points[i - 1].distance);
            PSVECAdd(&direction, &path->points[i - 1].position, &direction);
            position.y = direction.y;
            next.y = 0.0f;
            previous.y = 0.0f;
            PSVECSubtract(&next, &previous, &direction);
            fn_800EA3D0(&direction, &direction);
            PSVECScale(&direction, &direction, distance - path->points[i - 1].distance);
            PSVECAdd(&direction, &path->points[i - 1].position, &direction);
            position.x = direction.x;
            position.z = direction.z;
            target = path->points[i].position;
        }
    }
    *outPosition = position;
    outRotation->x = 0.0f;
    outRotation->y = fn_800E91BC(&position, &target);
    outRotation->z = 0.0f;
    PSVECSubtract(&target, &position, outOffset);
}
