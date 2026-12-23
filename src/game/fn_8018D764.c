#include "game.h"

typedef struct Actor {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x174 - 0x90];
    u32 flags174;
    u32 flags178;
    u8 pad17C[0x184 - 0x17C];
    GameVec3 position184;
    u8 pad190[0x19C - 0x190];
    GameVec3 vector19C;
    u8 pad1A8[0x1270 - 0x1A8];
} Actor;

typedef struct ActorWork {
    u8 pad0[4];
    Actor *actors;
    u8 pad8[0x38 - 0x8];
    u32 actorCount;
} ActorWork;

#define WORK ((ActorWork *)lbl_803381B0)

f32 fn_800E90A4(GameVec3 *a, GameVec3 *b);
f32 sqrtf(f32);
s32 fn_8018A114(GameVec3 *position, void *area);

void fn_8018D764(f32 range, void *area)
{
    Actor *source;
    Actor *actor;
    s16 i;

    for (i = 0; i < WORK->actorCount; i++) {
        source = &WORK->actors[i];
        if ((source->flags8C & 3) == 3 && (source->flags178 & 0x4000)) {
            break;
        }
    }
    if (i >= WORK->actorCount) {
        return;
    }
    for (i = 0; i < WORK->actorCount; i++) {
        actor = &WORK->actors[i];
        if ((actor->flags8C & 3) == 3 && (actor->flags178 & 0x8000)) {
            if (sqrtf(fn_800E90A4(&source->position184, &actor->position184)) < range) {
                if (fn_8018A114(&actor->vector19C, area)) {
                    actor->flags174 |= 0x100;
                }
            }
        }
    }
}
