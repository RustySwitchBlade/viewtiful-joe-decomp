#include "game.h"

typedef struct Effect {
    u8 pad0[0x98];
    f32 value98;
    f32 value9C;
    u8 padA0[0xA4 - 0xA0];
    u8 stateA4;
    u8 padA5[0xB4 - 0xA5];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xCA - 0xC8];
    u8 kindCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10B - 0xD6];
    u8 value10B;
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
void fn_800C4AE4(Effect *, u16, u8);
void fn_8019CAC0(void *);

/*
 * Grows value98, damps valueB4 and starts the next animation id each time one ends. After the last id, which depends on
 * kindCA, kind 0 keeps running with other rates and the other kinds are deleted.
 */
void fn_800D2D94(Effect *effect)
{
    f32 step = lbl_803381B0->value52484;

    if (effect->kindCA != 4) {
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            effect->value10B = 4;
            effect->value98 += effect->value9C * step;
        } else {
            effect->value10B = 0x10;
            if (effect->kindCA == 2) {
                effect->value10B = 3;
            }
            effect->value98 += effect->value9C * step * 2.0f;
        }
    }
    effect->valueB4 *= __ieee754_pow(effect->valueC4, lbl_803381B0->value52478);
    if (fn_800C4C4C(effect) == 2) {
        s32 last = 0x14D;

        if (effect->kindCA == 0) {
            last = 0x14D;
        }
        if (effect->kindCA == 1) {
            last = 0x2AA;
        }
        if (effect->kindCA == 2) {
            last = 0x14D;
        }
        if (effect->value222 < last) {
            effect->value24D = 0;
            effect->value24E = 0;
            effect->valueD4 = 0;
            effect->value228 = 0.0f;
            effect->value224++;
            effect->value222++;
            fn_800C4AE4(effect, effect->value222, 0);
            effect->stateA4 = 1;
        } else if (effect->stateA4 == 1) {
            effect->flagsD0 &= ~0x2000;
            effect->valueD4 = 0;
            effect->value9C = 0.01f;
            effect->stateA4 = 2;
            if (effect->kindCA == 0) {
                effect->value10C = 0x1040100;
                effect->valueC4 = 0.9f;
            } else {
                fn_8019CAC0(effect);
            }
        }
    }
}
