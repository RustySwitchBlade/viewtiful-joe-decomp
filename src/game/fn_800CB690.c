#include "game.h"

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 velocity;
    u8 pad64[0x74 - 0x64];
    GameVec3 rotation;
    u8 pad80[0x98 - 0x80];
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
    u32 flags10C;
} Effect;

void PSVECScale(GameVec3 *in, GameVec3 *out, f32 scale);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *sum);
void PSMTXMultVec(GameMatrix m, GameVec3 *src, GameVec3 *dst);
f64 __ieee754_pow(f64 x, f64 y);
void fn_800F89C4(GameMatrix m, GameVec3 rotation);
s32 fn_800C4C4C(Effect *effect);

/* Moves the effect by its velocity turned by its rotation, steps value98 and valueB4, and once fn_800C4C4C returns 2
   switches stateA4 from 1 to 2 with new rates. The first branch scales the step by the game's value52478. */
void fn_800CB690(Effect *effect)
{
    GameVec3 step;
    GameMatrix m;

    if (lbl_803381B0->value52478 != 1.0f && !(effect->flagsD0 & 8)) {
        PSVECScale(&effect->velocity, &step, lbl_803381B0->value52478);
        fn_800F89C4(m, effect->rotation);
        PSMTXMultVec(m, &step, &step);
        PSVECAdd(&effect->position, &step, &effect->position);
        effect->value98 += effect->value9C * lbl_803381B0->value52478;
        effect->valueB4 *= __ieee754_pow(effect->valueC4, lbl_803381B0->value52478);
    } else {
        fn_800F89C4(m, effect->rotation);
        PSMTXMultVec(m, &effect->velocity, &step);
        PSVECAdd(&effect->position, &step, &effect->position);
        effect->value98 += effect->value9C;
        effect->valueB4 *= effect->valueC4;
    }
    if (fn_800C4C4C(effect) == 2 && effect->stateA4 == 1) {
        effect->valueC4 = 0.86f;
        effect->flags10C = 0x1040100;
        effect->flagsD0 &= ~0x2000;
        effect->valueD4 = 0;
        effect->velocity.z *= 0.1f;
        effect->value9C = 0.02f;
        effect->stateA4 = 2;
    }
}
