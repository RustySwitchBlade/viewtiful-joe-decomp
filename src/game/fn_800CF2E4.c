#include "game.h"
#include "game_math.h"

/* Per-effect work at Effect+0x114. */
typedef struct EffectWork {
    GameVec3 target; /* 0x00 */
    GameVec3 start;  /* 0x0C */
    u16 frame;       /* 0x18 */
    u16 count1A;     /* 0x1A */
} EffectWork;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position; /* 0x40 */
    u8 pad4C[0x58 - 0x4C];
    GameVec3 velocity; /* 0x58 */
    u8 pad64[0x74 - 0x64];
    GameVec3 rotation; /* 0x74 */
    GameVec3 spin;     /* 0x80 */
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    f32 value9C;
    u8 padA0[0xA4 - 0xA0];
    u8 stateA4;
    u8 padA5[0xA8 - 0xA5];
    f32 valueA8;
    f32 valueAC;
    f32 valueB0;
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10B - 0xD6];
    u8 step10B;
    u32 mode10C;
    u8 pad110[0x114 - 0x110];
    EffectWork work; /* 0x114 */
} Effect;

void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void fn_800C49D4();
s32 fn_800C4C4C(Effect *e);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void fn_8019CAC0(Effect *e);
extern void (*lbl_802211C8[])(Effect *e);

/* Calls the handler for stateA4, then fn_8019CAC0 once valueB4 or all of valueA8, valueAC and valueB0 are below 1. */
void fn_800CF2E4(Effect *e)
{
    s32 done = 0;

    if (lbl_803381B0->flagsA8C & 0x80) {
        e->flagsD0 |= 0x100000;
    }
    if (e->flagsD0 & 1) {
        fn_8019CAC0(e);
        return;
    }
    lbl_802211C8[e->stateA4](e);
    if (e->valueB4 < 1.0f || (e->valueA8 < 1.0f && e->valueAC < 1.0f && e->valueB0 < 1.0f)) {
        done = 1;
    }
    if (done) {
        fn_8019CAC0(e);
    }
}

void fn_800CF3B0(Effect *e)
{
    fn_800C49D4();
    e->stateA4 = 1;
}

/*
 * States 1 to 3 of lbl_802211C8: moves the effect from start to target in 12 steps and adds the velocity, rotated.
 * The first time fn_800C4C4C returns 2 selects state 2; from the fifth time after that on, valueB4 shrinks.
 */
void fn_800CF3E4(Effect *e)
{
    EffectWork *work = &e->work;
    GameVec3 offset;
    GameMatrix m;

    if (work->frame <= 11) {
        e->position.x = (work->target.x - work->start.x) / 12.0f * work->frame;
        e->position.x += work->start.x;
        e->position.y = (work->target.y - work->start.y) / 12.0f * work->frame;
        e->position.y += work->start.y;
        e->position.z = (work->target.z - work->start.z) / 12.0f * work->frame;
        e->position.z += work->start.z;
        work->frame++;
    } else {
        e->position.x = work->target.x;
        e->position.y = work->target.y;
        e->position.z = work->target.z;
        e->step10B = 8;
        work->frame = 12;
    }
    fn_800F89C4(m, e->rotation);
    PSMTXMultVec(m, &e->velocity, &offset);
    PSVECAdd(&e->position, &offset, &e->position);
    PSVECAdd(&e->rotation, &e->spin, &e->rotation);
    e->value98 += e->value9C;
    e->valueB4 *= e->valueC4;
    if (fn_800C4C4C(e) == 2) {
        if (e->stateA4 == 1) {
            e->stateA4 = 2;
            work->count1A = 0;
        } else if (e->stateA4 == 2) {
            work->count1A++;
            if (work->count1A > 4) {
                e->mode10C = 0x01040100;
                e->flagsD0 &= ~0x2000;
                e->valueC4 = 0.9f;
                e->valueD4 = 0;
                e->stateA4 = 2;
            }
        }
    }
}
