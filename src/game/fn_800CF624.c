#include "game.h"
#include "game_math.h"

/* Per-effect work at Effect+0x114. */
typedef struct EffectWork {
    f32 angle; /* 0x00 */
    f32 time;  /* 0x04 */
} EffectWork;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position; /* 0x40 */
    u8 pad4C[0x58 - 0x4C];
    GameVec3 velocity; /* 0x58 */
    u8 pad64[0x70 - 0x64];
    f32 value70;       /* added to velocity.y */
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
    u8 padD6[0x10C - 0xD6];
    u32 mode10C;
    u8 pad110[0x114 - 0x110];
    EffectWork work; /* 0x114 */
} Effect;

f32 cosf(f32);
f32 sinf(f32);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
void fn_800C49D4();
s32 fn_800C4C4C(Effect *e);
void fn_8019CAC0(Effect *e);
f32 fn_8019D6A4(void);
extern void (*lbl_802211D8[])(Effect *e);

/* Calls the handler for stateA4, then fn_8019CAC0 once valueB4 or all of valueA8, valueAC and valueB0 are below 1. */
void fn_800CF624(Effect *e)
{
    if (!(lbl_803381B0->flagsA70 & 0x08000000)) {
        e->flagsD0 &= ~0x1000;
    } else {
        e->flagsD0 |= 0x1000;
    }
    if (e->flagsD0 & 1) {
        fn_8019CAC0(e);
        return;
    }
    lbl_802211D8[e->stateA4](e);
    if (e->valueB4 < 1.0f || (e->valueA8 < 1.0f && e->valueAC < 1.0f && e->valueB0 < 1.0f)) {
        fn_8019CAC0(e);
    }
}

void fn_800CF6EC(Effect *e)
{
    fn_800C49D4();
    e->stateA4 = 1;
    e->flagsD0 |= 0x6000;
}

/*
 * States 1 and 2 of lbl_802211D8: moves the effect by its velocity plus a cosine offset in x, with a sine for spin.z.
 * Once work.time has counted up to 16, the first nonzero result of fn_800C4C4C selects state 2 and makes valueB4 shrink.
 */
void fn_800CF72C(Effect *e)
{
    EffectWork *work = &e->work;

    work->angle += 0.25f;
    e->velocity.x = fn_8019D6A4() * 1.2f + e->velocity.y * 0.5f;
    e->velocity.y += e->value70;
    e->velocity.y += fn_8019D6A4() * 0.9f;
    if (e->velocity.y >= 8.0f) {
        e->velocity.y = 8.0f;
    }
    PSVECAdd(&e->position, &e->velocity, &e->position);
    e->position.x += cosf(work->angle) * 2.0f;
    e->spin.z = sinf(work->angle) * 360.0f * 1000.0f / 4096.0f;
    PSVECAdd(&e->rotation, &e->spin, &e->rotation);
    e->value98 += e->value9C;
    e->valueB4 *= e->valueC4;
    if (work->time >= 16.0f) {
        work->time = 16.0f;
        if (fn_800C4C4C(e) != 0 && e->stateA4 == 1) {
            e->flagsD0 &= ~0x2000;
            e->mode10C = 0x01040100;
            e->valueC4 = 0.8f;
            e->value9C = 0.02f;
            e->valueD4 = 0;
            e->stateA4 = 2;
        }
    } else {
        work->time += 1.0f;
    }
}
