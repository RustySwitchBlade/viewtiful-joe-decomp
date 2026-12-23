#include "game.h"

/* The Game fields this function uses. */
typedef struct Work {
    u8 pad0[0x1BFC];
    f32 value1BFC;
    f32 value1C00;
    u8 pad1C04[0x1CB8 - 0x1C04];
    f32 blend1CB8;
} Work;
#define WORK ((Work *)lbl_803381B0)

#define PI 3.14159274f

double fabs(double);
f32 sqrtf(f32);
f32 fn_800E906C(const GameVec3 *);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
f32 fn_800E92EC(const GameVec3 *, const GameVec3 *);
void fn_800EA3D0(GameVec3 *, GameVec3 *);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECScale(GameVec3 *in, GameVec3 *out, f32 scale);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);

/* Moves pos toward goal with the velocity vel, in the xz plane (mode 0) or along y (mode 1). As in the original, any
   other mode would use from, to and move unset; the callers pass only 0 and 1. */
void fn_800059C8(GameVec3 *pos, GameVec3 *goal, GameVec3 *vel, s32 mode)
{
    GameVec3 from;
    GameVec3 to;
    GameVec3 move;
    GameVec3 dir;
    GameMatrix rot;
    f32 time = 1.0f;
    f32 scaleXZ = 1.0f - WORK->blend1CB8 + 0.4f;
    f32 scaleY = 1.0f - WORK->blend1CB8 + 0.1f;
    f32 limit;
    f32 accel;
    f32 angle;

    if (scaleXZ > 1.0f) scaleXZ = 1.0f;
    if (scaleY > 1.0f) scaleY = 1.0f;
    switch (mode) {
    case 0:
        from.x = pos->x;
        from.y = 0.0f;
        from.z = pos->z;
        to.x = goal->x;
        to.y = 0.0f;
        to.z = goal->z;
        move.x = vel->x;
        move.y = 0.0f;
        move.z = vel->z;
        time = WORK->value1BFC * 30.0f * scaleXZ;
        break;
    case 1:
        from.x = 0.0f;
        from.y = pos->y;
        from.z = 0.0f;
        to.x = 0.0f;
        to.y = goal->y;
        to.z = 0.0f;
        move.x = 0.0f;
        move.y = vel->y;
        move.z = 0.0f;
        time = WORK->value1C00 * 30.0f * scaleY;
        break;
    }
    if (time < 1.0f) time = 1.0f;
    limit = sqrtf(fn_800E90A4(&to, &from)) / time;
    accel = sqrtf(fn_800E90A4(&to, &from)) / time / time;
    PSVECSubtract(&to, &from, &dir);
    fn_800EA3D0(&dir, &dir);
    PSVECScale(&dir, &dir, accel);
    PSVECAdd(&move, &dir, &move);
    if (fn_800E906C(&move) > limit) {
        fn_800EA3D0(&move, &move);
        PSVECScale(&move, &move, limit);
    }
    switch (mode) {
    case 0:
        vel->x = move.x;
        vel->z = move.z;
        pos->x += vel->x;
        pos->z += vel->z;
        break;
    case 1:
        vel->y = move.y;
        pos->y += vel->y;
        break;
    }
    fn_800EA3D0(&dir, &dir);
    fn_800EA3D0(&move, &move);
    angle = fn_800E92EC(&dir, &move);
    if (fabs(angle) < PI / 2) {
        PSMTXRotRad(rot, 'y', angle);
        PSMTXMultVec(rot, vel, vel);
    }
}
