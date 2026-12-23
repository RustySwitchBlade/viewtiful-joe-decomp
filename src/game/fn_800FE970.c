#include "game.h"
#include "game_entity.h"
#include "game_math.h"

typedef struct HitDef {
    s32 id;
    GameVec3 position;
    u8 pad10[0x1C - 0x10];
    f32 radius;
    u8 pad20[0x28 - 0x20];
    u32 flags;
    u16 value2C;
    u8 value2E;
    u8 value2F;
    u8 power;
    u8 pad31[3];
    u32 value34;
} HitDef;

struct HitRecord; /* what fn_800DD9A0 makes and returns, the Area in fn_800DD9A0.c */

u8 *fn_8019D610(void *, s32);
void PSMTXMultVec(void *, GameVec3 *, GameVec3 *);
struct HitRecord *fn_800DD9A0(GameEntity *, void *);

/* Submits a hit record at the bone's position, moved by offset if there is one. Returns what fn_800DD9A0 returns. */
struct HitRecord *fn_800FE970(void *unused, GameEntity *e, s32 bone, GameVec3 *offset,
                              f32 radius, u32 flags, s8 power)
{
    HitDef hit = {-1, {0.0f, 0.0f, 0.0f}, {0}, 0.0f, {0}, 0x00100002, 0, 0xFE, 0xFF, 0x0A, {0}, 0};
    GameVec3 local;
    u8 *m;

    m = fn_8019D610(*(void **)((u8 *)e + 0x84), bone);
    hit.radius = radius;
    hit.flags |= flags;
    hit.power = power;
    if (offset != 0) {
        local.x = *(f32 *)(m + 0x60) + offset->x;
        local.y = *(f32 *)(m + 0x64) + offset->y;
        local.z = *(f32 *)(m + 0x68) + offset->z;
        PSMTXMultVec(m, &local, &hit.position);
    } else {
        PSMTXMultVec(m, (GameVec3 *)(m + 0x60), &hit.position);
    }
    return fn_800DD9A0(e, &hit);
}
