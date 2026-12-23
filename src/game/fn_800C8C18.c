#include "game.h"

/* The part of the effect from 0x114 on. */
typedef struct EffectWork {
    GameVec3 vector0;
    u8 padC[0x10 - 0xC];
    f32 angle10;
    u8 pad14[0x18 - 0x14];
    u16 timer18;
    u16 timer1A;
} EffectWork;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    u8 pad64[0x70 - 0x64];
    f32 value70;
    GameVec3 rotation;
    u8 pad80[0xA5 - 0x80];
    u8 countA5;
    u8 padA6[0xB4 - 0xA6];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 scaleC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x114 - 0x110];
    EffectWork work;
    u8 pad130[0x364 - 0x130];
    f32 value364;
} Effect;

void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECScale(GameVec3 *in, GameVec3 *out, f32 scale);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *out);
f64 __ieee754_pow(f64 x, f64 y);
s32 fn_800C4C4C(void *effect);

/* Moves the effect by its rotated vector58, scaled by value52478 unless flag 8 is set. Below value364 the
   vector restarts from the work vector, which loses a quarter each time; the 11th time sets flag 1. Once
   timer1A has run out, a result of 1 from fn_800C4C4C sets flag 1 too. */
void fn_800C8C18(Effect *effect)
{
    EffectWork *work = &effect->work;
    f32 rate = lbl_803381B0->value52478;
    GameVec3 step;
    GameMatrix m;

    if (rate != 1.0f && !(effect->flagsD0 & 8)) {
        fn_800F89C4(m, effect->rotation);
        PSMTXMultVec(m, &effect->vector58, &step);
        PSVECScale(&step, &step, rate);
        PSVECAdd(&effect->position, &step, &effect->position);
        effect->vector58.y -= effect->value70 * 0.8f * rate;
        effect->valueB4 *= __ieee754_pow(effect->scaleC4, lbl_803381B0->value52478);
    } else {
        fn_800F89C4(m, effect->rotation);
        PSMTXMultVec(m, &effect->vector58, &step);
        PSVECAdd(&effect->position, &step, &effect->position);
        effect->vector58.y -= effect->value70 * 0.8f;
        effect->valueB4 *= effect->scaleC4;
    }
    if (effect->position.y < effect->value364) {
        work->vector0.x -= work->vector0.x * 0.25f;
        work->vector0.y -= work->vector0.y * 0.25f;
        work->vector0.z -= work->vector0.z * 0.25f;
        effect->vector58.x = work->vector0.x;
        effect->vector58.y = work->vector0.y;
        effect->vector58.z = work->vector0.z;
        work->timer18 = 360;
        work->angle10 = 0.0f;
        if (++effect->countA5 > 10) {
            effect->flagsD0 |= 1;
        }
        if (effect->countA5 == 1) {
            effect->flagsD0 &= ~0x2000;
            effect->value10C = 0x01040100;
            effect->scaleC4 = 0.95f;
        }
    }
    if (work->timer1A != 0) {
        work->timer1A--;
    } else if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}
