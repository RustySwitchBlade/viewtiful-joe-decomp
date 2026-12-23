/* A three-state sequence over the block at Game+0xC20: state 0 places three rows of sprites and one or
   two numbers, state 1 places the last group once countA2 passes 30, and state 2 returns 1 when a bit of
   0xC10 is set in lbl_8026E954 or enough calls have passed. Returns 0 until then. */
#include "game.h"

/* The argument: the sequence's state and a count of calls. */
typedef struct {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0xA2 - 0x93];
    s16 countA2;
} Sequence;

/* The object fn_800D6CE4 returns; only the field set here is named. */
typedef struct {
    u8 pad0[0x90];
    f32 value90;
} Sprite;

/* The block at Game+0xC20 (cleared by fn_800D62E0). */
typedef struct {
    u8 pad0[0x10];
    u8 rank10; /* indexes into the tables below */
    u8 rank11;
    u8 rank12;
    u8 rank13;
    u8 flag14;
    u8 pad15[0x1A - 0x15];
    s16 value1A;
    s16 value1C;
} Work;

extern u32 lbl_8026E954[];
extern s32 lbl_80221394[]; /* one id per row */
extern s32 lbl_802213A0[]; /* one id per rank */
extern s32 lbl_802213B4[]; /* a second id per rank, and its x and y offsets */
extern s32 lbl_802213C8[];
extern s32 lbl_802213DC[];

void *fn_800D6CE4(s32 x, s32 y, s32 a, f32 scale, s32 b);
void fn_800D6DDC(s32 x, s32 y, s32 a, f32 scale, s32 value, s32 b);

s32 fn_800D67D8(Sequence *seq) {
    Work *work = (Work *)((u8 *)lbl_803381B0 + 0xC20);

    switch (seq->state92) {
    case 0: {
        s16 i;
        s16 y;
        Sprite *sprite;

        lbl_803381B0->flagsA8C &= ~0x04000000;
        for (i = 0; i <= 2; i++) {
            fn_800D6CE4(-0xE8, (s16)(s32)(i * 32.0f + 128.0f), 1, 1.5f, lbl_80221394[i]);
            if (i == 2) {
                fn_800D6CE4(-0x53, 0x76, 1, 0.8f, lbl_802213A0[work->rank10]);
            }
            if (i == 1) {
                fn_800D6CE4(-0x53, 0x96, 1, 0.8f, lbl_802213A0[work->rank12]);
            }
            if (i == 0) {
                fn_800D6CE4(-0x53, 0xB6, 1, 0.8f, lbl_802213A0[work->rank11]);
            }
        }
        sprite = fn_800D6CE4(-0xE8, (s16)(s32)(i * 32.0f + 128.0f), 1, 1.5f, 0xAC);
        if (sprite != NULL) {
            sprite->value90 = 1.5f;
        }
        y = (s32)(i * 32.0f + 128.0f + 10.5f);
        fn_800D6CE4(-0xE8, y, 1, 1.5f, 0xAA);
        fn_800D6CE4(-0x49, y, 1, 0.5f, 0xC2);
        fn_800D6CE4(-0x32, y, 1, 1.5f, 0xAB);
        fn_800D6DDC(-0x1D, y, 1, 1.5f, work->value1A, 0);
        i++;
        if (work->value1C != 0) {
            y = (s32)(i * 32.0f + 128.0f + 10.5f);
            fn_800D6CE4(-0xE8, y, 1, 1.5f, 0x7B);
            fn_800D6CE4(-0x49, y, 1, 0.5f, 0xC2);
            fn_800D6CE4(-0x32, y, 1, 1.5f, 0xAB);
            fn_800D6DDC(-0x1D, y, 1, 1.5f, work->value1C, 0);
        }
        seq->countA2 = 0;
        seq->state92++;
        break;
    }
    case 1:
        if (++seq->countA2 > 30) {
            s32 id;

            if (work->flag14 != 0) {
                id = 0x16E;
            } else {
                id = lbl_802213A0[work->rank13];
            }
            fn_800D6CE4(0x118, 0x64, 0, 1.8f, 0x7E);
            fn_800D6CE4(0x15C, 0x64, 0, 1.8f, 0xAE);
            fn_800D6CE4(0x118, 0x88, 2, 1.5f, id);
            fn_800D6CE4((s16)(s32)(lbl_802213C8[work->rank13] + 349.0f),
                        (s16)(s32)(lbl_802213DC[work->rank13] + 187.0f), 0, 1.5f,
                        lbl_802213B4[work->rank13]);
            seq->state92++;
        }
        break;
    case 2:
        if (lbl_8026E954[0] & 0xC10) {
            return 1;
        }
        seq->countA2++;
        if (lbl_803381B0->flagsA70 & 0x08000000) {
            if (seq->countA2 > 120) {
                return 1;
            }
        } else if (seq->countA2 > 240) {
            return 1;
        }
        break;
    }
    return 0;
}
