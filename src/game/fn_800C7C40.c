#include "game.h"

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    f32 value64;
    u8 pad68[0x6C - 0x68];
    f32 angle6C;
    u8 pad70[0x74 - 0x70];
    GameVec3 rotation;
    GameVec3 vector80;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    f32 value9C;
    f32 valueA0;
    u8 stateA4;
    u8 padA5[0xA8 - 0xA5];
    f32 colorA8[4];
    f32 scaleB8[4];
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x228 - 0x110];
    f32 timer228;
} Effect;

#define PI 3.1415927f

u32 fn_8019D630(void);
f64 fn_801B5398(f64);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
s32 fn_800C4C4C(void *);
void fn_800C42C4(void *);
void fn_800C49D4(void *);
void fn_8019CAC0(void *);

extern void (*lbl_80221090[])(Effect *);

/* Passes the effect to fn_8019CAC0 when flag 1 is set; else calls the handler of its state and does the
   same once timer228 has run out, colorA8[3] is below 5 or the other three colours are below 1. */
void fn_800C7C40(Effect *effect)
{
    s32 done = 0;

    if (effect->flagsD0 & 1) {
        fn_8019CAC0(effect);
        return;
    }
    lbl_80221090[effect->stateA4](effect);
    fn_800C42C4(effect);
    if (effect->timer228 != 0.0f) {
        effect->timer228 -= 1.0f;
        if (effect->timer228 == 0.0f) {
            done = 1;
        }
    }
    if (effect->colorA8[3] < 5.0f
        || (effect->colorA8[0] < 1.0f && effect->colorA8[1] < 1.0f && effect->colorA8[2] < 1.0f)) {
        done = 1;
    }
    if (done) {
        fn_8019CAC0(effect);
    }
}

/* Sets state 1. */
void fn_800C7D2C(Effect *effect)
{
    fn_800C49D4(effect);
    effect->stateA4 = 1;
}

/* Moves an effect by vector58, whose z follows angle6C, and turns it by vector80. angle6C grows by a random
   amount of at least 1 and restarts above 360. The colour is scaled each frame; the end flag comes from
   fn_800C4C4C. */
void fn_800C7D60(Effect *effect)
{
    PSVECAdd(&effect->position, &effect->vector58, &effect->position);
    effect->vector58.z = fn_801B5398(effect->angle6C * PI / 180.0f) * 0.5;
    effect->angle6C += fn_8019D630() % (u32)effect->value64 + 1;
    if (effect->angle6C > 360.0f) {
        effect->angle6C = 0.0f;
    }
    PSVECAdd(&effect->rotation, &effect->vector80, &effect->rotation);
    effect->value98 += effect->value9C;
    effect->value9C *= effect->valueA0;
    effect->colorA8[0] *= effect->scaleB8[0];
    effect->colorA8[1] *= effect->scaleB8[1];
    effect->colorA8[2] *= effect->scaleB8[2];
    effect->colorA8[3] *= effect->scaleB8[3];
    if (effect->colorA8[3] < 128.0f) {
        effect->value10C = 0x01040100;
    }
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}
