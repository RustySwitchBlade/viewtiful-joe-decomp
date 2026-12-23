#include "game.h"

typedef struct AnimState {
    u32 words[16];
} AnimState;

typedef struct Snapshot {
    AnimState anim;
    f32 x;
    f32 y;
    f32 z;
    f32 pad4C;
    f32 angle;
    u32 pad54[4];
} Snapshot;

typedef struct Recorder {
    u8 pad0[0x60];
    f32 x;
    f32 y;
    f32 z;
    f32 pad6C;
    f32 angle;
    u8 pad74[0xCC - 0x74];
    AnimState anim;
    u8 pad10C[0x112C - 0x10C];
    Snapshot history[60];
} Recorder;

void fn_800FD5D8(Recorder *r)
{
    s32 i;

    r->history[0].anim = r->anim;
    r->history[0].x = r->x;
    r->history[0].y = r->y;
    r->history[0].z = r->z;
    r->history[0].angle = r->angle;
    for (i = 1; i < 60; i++) {
        *(Snapshot *)((u32)r->history + i * sizeof(Snapshot)) = r->history[0];
    }
}
