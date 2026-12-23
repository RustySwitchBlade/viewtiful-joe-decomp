#include "game.h"
#include "game_math.h"

void PSVECSubtract(const GameVec3 *, const GameVec3 *, GameVec3 *);
void PSVECScale(const GameVec3 *, f32, GameVec3 *);
void PSVECAdd(const GameVec3 *, const GameVec3 *, GameVec3 *);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);

void fn_800DC4DC(const GameVec3 *a, const GameVec3 *b,
                 const GameVec3 *radius, GameVec3 *out, f32 *distanceOut) {
    GameVec3 direction;
    GameVec3 first;
    GameVec3 second;
    f32 distance = sqrtf((*(f32 *)((u8 *)radius + 0x1C)) * (*(f32 *)((u8 *)radius + 0x1C)) +
                          (*(f32 *)((u8 *)radius + 0x20)) * (*(f32 *)((u8 *)radius + 0x20)));
    f32 half;

    PSVECSubtract(a, b, &direction);
    fn_800EA3D0(&direction, &direction);
    PSVECScale(&direction, distance, &direction);
    PSVECAdd(a, &direction, &first);
    PSVECSubtract(b, &direction, &second);
    half = 0.5f;
    out->x = (first.x - second.x) * half + second.x;
    out->y = (first.y - second.y) * half + second.y;
    out->z = (first.z - second.z) * half + second.z;
    *distanceOut = sqrtf(fn_800E90A4(out, &second));
}
