/* Asks fn_8012032C for sound `id` of the entity's group, unless flags of the game or the entity rule it out.
   Mode bit 0 skips the distance tests. Without it, a sound too far from the game's position19E8 is not
   requested, and value3D is set from the distance; bit 1 adds the same test for the height difference.
   Mode bit 2 ignores the entity's flag 0x80. */
#include "game.h"

#define GAME lbl_803381B0

/* The entity fields this file touches, by offset. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0x174 - 0x90];
    u32 flags174;
    u8 pad178[0x19C - 0x178];
    GameVec3 vector19C;
    u8 pad1A8[0x250 - 0x1A8];
    s32 value250;
    GameMatrix *matrix254;
    u8 pad258[0x795 - 0x258];
    s8 group795;
} Actor;

typedef struct SoundWork {
    u8 pad0[0x3D];
    s8 value3D;
    u8 pad3E;
    u8 value3F;
    u8 value40;
    u8 pad41[0x48 - 0x41];
    u16 flags48;
} SoundWork;

extern SoundWork lbl_802D95C0;

f32 sqrtf(f32 x);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
s32 fn_80126AC0(u16 group, s32 id);
s32 fn_8012032C(u16 group, s32 id, s32 arg);

s32 fn_80129E1C(Actor *entity, s32 id, s32 mode)
{
    SoundWork *work = &lbl_802D95C0;
    GameVec3 position;
    f32 distance;
    u32 drop;
    s32 value;

    work->flags48 = 0;
    if (GAME->flags574 & 0x08000000) {
        return 0;
    }
    if (entity->group795 & 0x80) {
        return 0;
    }
    if ((entity->flags8C & 3) != 3) {
        return 0;
    }
    if (!(mode & 4) && (entity->flags8C & 0x80)) {
        return 0;
    }
    if (!(GAME->flagsAA4 & 0x40000000)) {
        work->value3F = 0;
        work->flags48 |= 0x20;
    }
    if (!(entity->flags174 & 0x80)) {
        work->value40 = 0;
        work->flags48 |= 0x40;
    }
    if (!(mode & 1)) {
        if (entity->value250 == 0) {
            position = entity->vector19C;
        } else {
            PSMTXMultVec(*entity->matrix254, &entity->position, &position);
        }
        distance = sqrtf(__builtin_fabsf((GAME->position19E8.x - position.x) * (GAME->position19E8.x - position.x)
                                         + (GAME->position19E8.y - position.y) * (GAME->position19E8.y - position.y)
                                         + (GAME->position19E8.z - position.z) * (GAME->position19E8.z - position.z)));
        if (distance >= 1000.0f) {
            distance = (distance - 1000.0f) / 100.0f;
            drop = (u8)distance;
            drop *= 10;
            if (drop > 0x80) {
                return 0;
            }
            value = fn_80126AC0(entity->group795, id);
            work->value3D = 0x80 - drop;
            if (value > work->value3D) {
                work->value3D = value;
            }
            work->flags48 |= 8;
        }
        if (mode & 2) {
            distance = position.y - GAME->position19E8.y;
            if (distance >= -300.0f) {
                distance = (distance + 300.0f) / 100.0f;
                drop = (u8)distance;
                drop *= 3;
                if (drop > 0x80) {
                    return 0;
                }
                value = fn_80126AC0(entity->group795, id);
                work->value3D = 0x80 - drop;
                if (value > work->value3D) {
                    work->value3D = value;
                }
                work->flags48 |= 8;
            }
        }
    }
    return fn_8012032C(entity->group795, id, 0);
}

/* Constants no code refers to, a second copy of this function's pool; probably the pool of a similar
   function the original linker stripped. */
const f32 lbl_80206500[4] __attribute__((section(".rodata"))) = { 1000.0f, 100.0f, -300.0f, 300.0f };
