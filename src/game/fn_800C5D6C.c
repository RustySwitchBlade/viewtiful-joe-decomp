#include "game.h"

typedef struct Owner {
    u8 pad0[0x90];
    s32 value90;
} Owner;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 velocity;
    u8 pad64[0x74 - 0x64];
    GameVec3 rotation;
    GameVec3 spin;
    u8 pad8C[0x98 - 0x8C];
    f32 scale;
    f32 scaleSpeed;
    u8 padA0[0xA4 - 0xA0];
    u8 stateA4;
    u8 padA5[0xA8 - 0xA5];
    f32 color[4];
    f32 colorDamping[4];
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    u8 work114[0x258 - 0x114];
    Owner *owner258;
} Effect;

/* The part of the effect from 0x114 on. */
typedef struct EffectWork {
    u32 flags0;
    s32 value4;
} EffectWork;

typedef f32 Mtx[3][4];

void fn_800F89C4(Mtx, GameVec3);
void PSMTXMultVec(Mtx, GameVec3 *, GameVec3 *);
void PSVECScale(GameVec3 *, GameVec3 *, f32);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
f64 __ieee754_pow(f64, f64);
s32 fn_800C4C4C(Effect *);
void fn_800C5C38(Effect *);

/* Moves the effect along its velocity turned by its rotation, and steps its rotation, scale and color[3], all scaled by
   value52478 when that is not 1 and flag 8 is clear. Calls fn_800C5C38 when fn_800C4C4C returns 2 in state 1, or when
   flags0 & 1 is set and the upper half of the owner's value90 differs from that of value4. */
void fn_800C5D6C(Effect *effect)
{
    EffectWork *work = (EffectWork *)effect->work114;
    f32 speed = lbl_803381B0->value52478;
    s32 done = 0;
    GameVec3 step;
    GameVec3 turn;
    Mtx matrix;

    if (speed != 1.0f && !(effect->flagsD0 & 8)) {
        fn_800F89C4(matrix, effect->rotation);
        PSMTXMultVec(matrix, &effect->velocity, &step);
        PSVECScale(&step, &step, speed);
        PSVECAdd(&effect->position, &step, &effect->position);
        PSVECScale(&effect->spin, &turn, speed);
        PSVECAdd(&effect->rotation, &turn, &effect->rotation);
        effect->scale += effect->scaleSpeed * speed;
        effect->color[3] *= __ieee754_pow(effect->colorDamping[3], speed);
        if (fn_800C4C4C(effect) == 2) {
            done = effect->stateA4 == 1;
        }
    } else {
        fn_800F89C4(matrix, effect->rotation);
        PSMTXMultVec(matrix, &effect->velocity, &step);
        PSVECAdd(&effect->position, &step, &effect->position);
        PSVECAdd(&effect->rotation, &effect->spin, &effect->rotation);
        effect->scale += effect->scaleSpeed;
        effect->color[3] *= effect->colorDamping[3];
        if (fn_800C4C4C(effect) == 2) {
            if (effect->stateA4 == 1) {
                done = 1;
            }
        }
    }
    if ((work->flags0 & 1) && effect->owner258 != NULL
        && (work->value4 & 0xFFFF0000) != (effect->owner258->value90 & 0xFFFF0000)) {
        done = 1;
    }
    if (done) {
        fn_800C5C38(effect);
    }
}
