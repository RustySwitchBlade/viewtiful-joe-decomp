#include "game.h"

/* The fields of lbl_802C6280 used here. */
typedef struct EffectPlayer {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 pad92[0x1040 - 0x92];
    s32 value1040;
    s32 value1044;
} EffectPlayer;

/* What the effect keeps at 0x114. */
typedef struct EffectWork {
    s32 value0;
    u8 kind;
    u8 state;
} EffectWork;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 velocity;
    u8 pad64[0x74 - 0x64];
    GameVec3 rotation;
    GameVec3 rotationStep;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    f32 value9C;
    u8 padA0[0xA4 - 0xA0];
    u8 stateA4;
    u8 padA5[0xB4 - 0xA5];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 value10C;
    u8 pad110[0x114 - 0x110];
    EffectWork work;
} Effect;

void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECScale(GameVec3 *in, GameVec3 *out, f32 scale);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
f64 __ieee754_pow(f64 x, f64 y);
s32 fn_800C3358(void *effect, s32 id);
s32 fn_800C4C4C(void *effect);

/*
 * Moves the effect one step, scaled by value52478 unless flag 8 is set. In state 1 it goes to state 2 when
 * fn_800C4C4C returns 2; if it is still in state 1 and the kind and state in `work` are no longer those of
 * lbl_802C6280, it sets flag 1.
 */
void fn_800D1858(Effect *effect) {
    EffectPlayer *player = (EffectPlayer *)&lbl_802C6280;
    EffectWork *work = &effect->work;
    f32 rate = lbl_803381B0->value52478;
    GameVec3 step;
    GameVec3 scaled;
    GameMatrix m;

    if (rate != 1.0f && !(effect->flagsD0 & 8)) {
        fn_800F89C4(m, effect->rotation);
        PSMTXMultVec(m, &effect->velocity, &step);
        PSVECScale(&step, &step, rate);
        PSVECAdd(&effect->position, &step, &effect->position);
        PSVECScale(&effect->rotationStep, &scaled, rate);
        PSVECAdd(&effect->rotation, &scaled, &effect->rotation);
        effect->value98 += effect->value9C * rate;
        effect->valueB4 *= __ieee754_pow(effect->valueC4, rate);
        if (fn_800C4C4C(effect) == 2 && effect->stateA4 == 1) {
            effect->valueC4 = 0.9f;
            effect->value10C = 0x01040100;
            effect->flagsD0 &= ~0x2000;
            effect->valueD4 = 0;
            if (fn_800C3358(effect, 0x13F)) {
                effect->value9C = -0.15f;
            } else {
                effect->value9C = 0.02f;
            }
            effect->stateA4 = 2;
        }
    } else {
        fn_800F89C4(m, effect->rotation);
        PSMTXMultVec(m, &effect->velocity, &step);
        PSVECAdd(&effect->position, &step, &effect->position);
        PSVECAdd(&effect->rotation, &effect->rotationStep, &effect->rotation);
        effect->value98 += effect->value9C;
        effect->valueB4 *= effect->valueC4;
        if (fn_800C4C4C(effect) == 2 && effect->stateA4 == 1) {
            effect->valueC4 = 0.9f;
            effect->value10C = 0x01040100;
            effect->flagsD0 &= ~0x2000;
            effect->valueD4 = 0;
            if (fn_800C3358(effect, 0x13F)) {
                effect->value9C = -0.15f;
            } else {
                effect->value9C = 0.02f;
            }
            effect->stateA4 = 2;
        }
    }
    if (effect->stateA4 == 1) {
        if (work->kind != player->kind90 || work->state != player->state91) {
            /* A second pointer to the same object: the original loads the address again here. */
            EffectPlayer *target = (EffectPlayer *)&lbl_802C6280;

            if (work->value0 == 0) {
                target->value1040 = 0;
            }
            if (work->value0 == 1) {
                target->value1044 = 0;
            }
            effect->flagsD0 |= 1;
        }
    }
}
