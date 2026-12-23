#include "game.h"

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x98 - 0x4C];
    f32 scale;
    f32 scaleSpeed;
    u8 padA0[0xA4 - 0xA0];
    u8 stateA4;
    u8 padA5[0xB4 - 0xA5];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 dampingC4;
    u8 padC8[0xCA - 0xC8];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10B - 0xD6];
    u8 step10B;
    u32 value10C;
    u8 pad110[0x222 - 0x110];
    u16 value222;
    u16 value224;
    u8 pad226[0x228 - 0x226];
    f32 value228;
    u8 pad22C[0x24D - 0x22C];
    u8 value24D;
    u8 value24E;
} Effect;

f64 __ieee754_pow(f64, f64);
s32 fn_800C4C4C(Effect *);
Effect *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C4AE4(Effect *, u16, u8);

/* Steps the effect's scale, valueB4 and animation. Each time fn_800C4C4C returns 2 it spawns an effect of its own type
   at its position and goes on to the next value222; at the last one (0x14D, or 0x2AA when valueCA is 1) it goes from
   state 1 to state 2 instead. */
void fn_800C69A0(Effect *effect)
{
    f32 speed = lbl_803381B0->value52484;

    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        effect->step10B = 4;
        effect->scale += effect->scaleSpeed * speed;
    } else {
        effect->step10B = 16;
        effect->scale += effect->scaleSpeed * speed * 2.0f;
    }
    effect->valueB4 *= __ieee754_pow(effect->dampingC4, lbl_803381B0->value52478);
    if (fn_800C4C4C(effect) == 2) {
        s32 last = 0x14D;

        if (effect->valueCA == 1) {
            last = 0x2AA;
        }
        if (effect->value222 < last) {
            Effect *copy = fn_800C513C(effect->value222, 1, &effect->position);

            if (copy != NULL) {
                copy->value10C = 0x01040100;
                effect->step10B = 4;
                copy->scale = effect->scale;
                copy->dampingC4 = 0.9f;
            }
            effect->value24D = 0;
            effect->value24E = 0;
            effect->value222++;
            effect->valueD4 = 0;
            effect->value228 = 0.0f;
            effect->value224++;
            fn_800C4AE4(effect, effect->value222, 0);
            effect->stateA4 = 1;
        } else if (effect->stateA4 == 1) {
            effect->flagsD0 &= ~0x2000;
            effect->value10C = 0x01040100;
            effect->dampingC4 = 0.9f;
            effect->scaleSpeed = 0.01f;
            effect->valueD4 = 0;
            effect->stateA4 = 2;
        }
    }
}
