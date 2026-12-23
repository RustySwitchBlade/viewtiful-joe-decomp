#include "game.h"
u32 fn_8019D630(void);
void *fn_800C5228(s32, s32, GameVec3 *, s32);
void GXBegin(s32, s32, s32);
void fn_800E2288(void);
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s32, s32, s32, s32, s32, s32, s32, s32);
void fn_801A9BEC(s32, void *, u32, s32);
extern void *lbl_80338248;
extern f32 lbl_8024A5DC[256];   /* one period of a wave, 256 steps */

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a scalar would be addressed as small data. */
typedef union { s8 s8v; s16 s16v; u32 u32v; f32 f32v; } Pipe;
extern volatile Pipe GXWGFifo[];
static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    GXWGFifo[0].s16v = x;
    GXWGFifo[0].s16v = y;
    GXWGFifo[0].s16v = z;
}
static inline void GXTexCoord2s16(s16 s, s16 t) {
    GXWGFifo[0].s16v = s;
    GXWGFifo[0].s16v = t;
}

/* One of the pieces placed here; the fields after `y` are only written in this function. */
typedef struct Piece {
    s16 x;
    s16 y;
    s16 value4;
    s16 value6;
    u8 pad8[0x4c - 8];
} Piece;
/* The screen-effect work area: only the fields used here. */
typedef struct State {
    u8 pad0[0x4c];
    u8 texture[0xce - 0x4c];
    u8 valueCE;
    u8 padCF[0xea - 0xcf];
    s16 countEA;
    u8 padEC[0xee - 0xec];
    s16 countEE;
    s16 timer;
    s16 kind;
    s16 strength;
    s16 period;
    u8 padF8[0xfc - 0xf8];
    s16 timerFC;
    u8 padFE[0x10c - 0xfe];
    s16 started;
    s16 value10E;
    s16 value110;
    s16 value112;
    s16 value114;
    u8 pad116[0x122 - 0x116];
    s16 level122;
    s16 level124;
    s16 level126;
    s16 level128;
    u8 pad12A[0x2b1a4 - 0x12a];
    Piece pieces[256];
    u8 pad2FDA4[0x3e1a4 - 0x2fda4];
    s16 phases[8];
} State;
#define ST ((State *)lbl_80338248)
/* The screen-effect flag words, one bit per effect: as the game sets them, as latched for
   this frame, and as they were latched before that (see fn_801AD494). */
typedef struct EffectFlags { u8 pad[0xa98]; u32 requested[1]; u32 current[1]; u32 previous[1]; } EffectFlags;
#define EFFECTS ((EffectFlags *)lbl_803381B0)
#define EFFECT_BIT(effect) (0x80000000U >> ((effect) & 31))
#define NEWLY_SET(word, effect) ((EFFECTS->current[word] ^ EFFECTS->previous[word]) & EFFECTS->current[word] & EFFECT_BIT(effect))

/* A screen effect, called with its flag bit number. Restarts its timer and picks random phases
   when the bit is newly set, then redraws the screen picture as seven strips, each corner
   shifted sideways by the wave at its phase, less as the timer runs out; an edge that would
   uncover the side of the screen stays there. Clears the bit once the timer is at 0. */
void fn_801AD708(s32 effect)
{
    s16 i;

    fn_801A9BEC(4, ST->texture, 0x805c8000, 0);
    if (NEWLY_SET(effect >> 5, effect)) {
        for (i = 0; i < 7; i++) ST->phases[i] = fn_8019D630();
        ST->timerFC = 20;
    }
    if (ST->timerFC <= 0) {
        EFFECTS->requested[effect >> 5] &= ~EFFECT_BIT(effect);
        return;
    }
    ST->timerFC--;
    fn_801A94E0();
    fn_801A9614(3, -1, 4, 5, 1, 0);
    for (i = 0; i < 7; i++) {
        ST->phases[i] += 10;
        if (ST->phases[i] > 255) ST->phases[i] -= 256;
    }
    for (i = 0; i < 7; i++) {
        s32 left0, left1, right0, right1;
        s32 top, bottom;
        s16 u0, u1;
        s32 v0, v1;

        /* The last strip reads phases[7], which this function never sets. */
        left0 = lbl_8024A5DC[ST->phases[i]] * ST->timerFC * 3.0f;
        left1 = lbl_8024A5DC[ST->phases[i + 1]] * ST->timerFC * 3.0f;
        right0 = left0 + 0x200;
        right1 = left1 + 0x200;
        top = i * 64;
        bottom = (i + 1) * 64;
        if (left0 > 0) left0 = 0;
        if (left1 > 0) left1 = 0;
        if (right0 < 0x200) right0 = 0x200;
        if (right1 < 0x200) right1 = 0x200;
        u0 = 0;
        u1 = 0x100;
        v0 = (top << 8) / 448;
        v1 = (bottom << 8) / 448;
        GXBegin(0x98, 0, 4);
        GXPosition3s16(left0, top, 0);
        GXTexCoord2s16(u0, v0);
        GXPosition3s16(right0, top, 0);
        GXTexCoord2s16(u1, v0);
        GXPosition3s16(left1, bottom, 0);
        GXTexCoord2s16(u0, v1);
        GXPosition3s16(right1, bottom, 0);
        GXTexCoord2s16(u1, v1);
    }
    fn_800E2288();
}

/* A screen effect. Counts its calls from 0 to 60, sets a byte unless the count is 59, then
   calls fn_801A9AE4 for the whole screen. */
void fn_801ADA18(s32 effect)
{
    ST->countEA++;
    if (ST->countEA > 60) ST->countEA = 0;
    if (ST->countEA != 59) ST->valueCE = 1;
    fn_801A94E0();
    fn_801A9614(0, -0x30, 4, 5, 0, 0);
    fn_801A9AE4(0, 0, 0x200, 0x1c0, 0, 0, 0x100, 0x100);
}

/* Updates a screen effect, called with its flag bit number. Calls fn_800C5228 with one of ten
   ids and a random position, and moves the first four pieces by 100 in y; a piece is placed
   anew once its y is no longer negative, or when the bit is newly set. While the timer is 0,
   a 1 in 60 chance per call starts it with a random kind, strength and period. It then runs
   for three periods: one level rises over the first and falls over the second, another does
   the same one period later, and the kind says which of the two, their mean or 0 goes into
   each of the four output levels. */
void fn_801ADAB4(s32 effect, s32 unused)
{
    GameVec3 position;      /* z is never set, as in the original */
    s32 sprites[10] = {0x8130, 0x8131, 0x8132, 0x8133, 0x8134, 0x8135, 0x8136, 0x8137, 0x8138, 0x8139};
    s16 i;

    ST->value110 = ST->value10E = 0;
    if ((u8)(fn_8019D630() % 10) == 0) {
        ST->value10E = (s8)fn_8019D630() % 2;
        ST->value110 = (s8)fn_8019D630() % 2;
    }
    ST->countEE++;
    for (i = 0; i < 1; i++) {
        position.x = (s8)fn_8019D630() * 2 + 0x100;
        position.y = (s8)fn_8019D630() * 2 + 0xe0;
        fn_800C5228(sprites[(u8)(fn_8019D630() % 10)], 0xa, &position, 6);
    }
    ST->value112 = fn_8019D630() & 0x3f;
    ST->value114 = fn_8019D630() & 0x3f;
    for (i = 0; i < 4; i++) {
        Piece *piece = &ST->pieces[i];
        s32 done;

        piece->y += 100;
        done = piece->y >= 0;
        if (done || NEWLY_SET(effect >> 5, effect)) {
            piece->x = (s8)fn_8019D630() * 2 + 0x100;
            piece->y = -0x540;
            piece->value4 = (fn_8019D630() & 1) ? (u8)(fn_8019D630() % 20) + 20 : -((u8)(fn_8019D630() % 20) + 20);
            /* The original divides by 0 here too, one time in five. */
            piece->y += 0x540 / (u8)(fn_8019D630() % 5);
            piece->value6 = (fn_8019D630() & 0x1f) + 0x10;
        }
    }
    ST->started = 0;
    if (ST->timer == 0) {
        if ((u8)(fn_8019D630() % 60) == 0) {
            ST->started = 1;
            ST->kind = (u8)(fn_8019D630() % 6);
            ST->strength = (fn_8019D630() & 0x1f) | 0x20;
            ST->period = (u8)(fn_8019D630() % 3) + 3;
        }
    }
    if (ST->timer != 0 || ST->started != 0) {
        s32 period = ST->period;
        s32 strength = ST->strength;
        s32 time;
        u32 first, second, mean;
        s32 a, b, c, d;

        time = ST->timer;
        if (time > period) time = period * 2 - time;
        if (time < 0) time = 0;
        first = (u32)(time * strength) / period;
        time = ST->timer - period;
        if (time > period) time = period * 2 - time;
        if (time < 0) time = 0;
        second = (u32)(time * strength) / period;
        mean = (first + second) / 2;
        ST->timer++;
        if (ST->timer > period * 3) ST->timer = 0;
        switch (ST->kind) {
        case 0: a = first; b = mean; c = mean; d = second; break;
        case 1: a = mean; b = first; c = second; d = mean; break;
        case 2: a = first; b = second; c = first; d = second; break;
        case 3: a = second; b = first; c = second; d = first; break;
        case 4: a = first; b = 0; c = first; d = 0; break;
        default: a = 0; b = first; c = 0; d = first; break;
        }
        ST->level122 = a;
        ST->level124 = b;
        ST->level126 = c;
        ST->level128 = d;
    }
}
