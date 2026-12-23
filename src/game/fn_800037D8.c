/* Sets value1BFC and value1C00, two factors between 0 and 1, by the current state: stepped down by 0.01, fixed, or
   from the averages of the last ten distances between the target's position60 and position25C. */
#include "game.h"

/* The target as this function sees it. */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x25C - 0x6C];
    GameVec3 position25C;
} FactorTarget;

/* Game as this function sees it; game.h names only some of these fields. */
typedef struct {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0xA78 - 0xA74];
    u32 flagsA78;
    u8 padA7C[0xAA4 - 0xA7C];
    u32 flagsAA4;
    u8 padAA8[0x19EC - 0xAA8];
    f32 value19EC;
    u8 pad19F0[0x1AB8 - 0x19F0];
    GameVec3 position1AB8;
    u8 pad1AC4[0x1AE8 - 0x1AC4];
    GameVec3 position1AE8;
    u8 pad1AF4[0x1BF6 - 0x1AF4];
    u8 state1BF6;
    u8 pad1BF7[0x1BFC - 0x1BF7];
    f32 value1BFC;
    f32 value1C00;
    f32 history1C04[10];
    f32 history1C2C[10];
    s32 wait1C54;
    u8 pad1C58[0x1DCC - 0x1C58];
    FactorTarget *target;     /* 0x1DCC */
    u8 pad1DD0[0x5244D - 0x1DD0];
    u8 state5244D;
} FactorWork;
#define WORK ((FactorWork *)lbl_803381B0)

f32 sqrtf(f32 x);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E90EC(const GameVec3 *a, const GameVec3 *b);
f32 fn_800E9110(const GameVec3 *a, const GameVec3 *b);

void fn_800037D8(void) {
    FactorTarget *target = WORK->target;
    s32 mode = 0;

    if (WORK->flagsA78 & 0x20000000) {
        mode = 1;
    }
    if (WORK->state1BF6 == 1) {
        mode = 2;
    }
    if (WORK->flagsA78 & 0x8000000) {
        mode = 4;
    }

    switch (mode) {
    case 1:
        if (WORK->state5244D == 9) {
            if (sqrtf(fn_800E90A4(&WORK->position1AB8, &WORK->position1AE8)) < 1.0f) {
                WORK->value1C00 = WORK->value1BFC = 0.03f;
            } else {
                WORK->value1C00 = WORK->value1BFC = 0.1f;
            }
            if (WORK->flagsA78 & 0x10000000) {
                WORK->value1C00 = WORK->value1BFC = 0.3f;
            }
        }
        WORK->value1BFC -= 0.01f;
        WORK->value1C00 -= 0.01f;
        if (WORK->value1BFC <= 0.0f) {
            WORK->value1BFC = 0.0f;
        }
        if (WORK->value1C00 <= 0.0f) {
            WORK->value1C00 = 0.0f;
        }
        break;
    case 2:
        WORK->value1C00 = WORK->value1BFC = 0.1f;
        break;
    case 4:
        break;
    default:
        if (WORK->wait1C54 <= 0) {
            f32 sum1C04;
            f32 sum1C2C;
            s16 i;

            for (i = 9; i > 0; i--) {
                WORK->history1C04[i] = WORK->history1C04[i - 1];
                WORK->history1C2C[i] = WORK->history1C2C[i - 1];
            }
            WORK->history1C04[0] = sqrtf(fn_800E90EC(&target->position60, &target->position25C));
            WORK->history1C2C[0] = sqrtf(fn_800E9110(&target->position60, &target->position25C));

            sum1C04 = 0.0f;
            sum1C2C = 0.0f;
            for (i = 0; i < 10; i++) {
                sum1C04 += WORK->history1C04[i];
                sum1C2C += WORK->history1C2C[i];
            }
            sum1C04 /= 10.0f;
            sum1C2C /= 10.0f;
            if (sum1C04 > 9.0f) {
                sum1C04 = 9.0f;
            }
            WORK->value1BFC = 1.0f - sum1C04 / 11.0f;
            if (WORK->value1BFC > 1.0f) {
                WORK->value1BFC = 1.0f;
            }
            if (WORK->value1BFC < 0.01f) {
                WORK->value1BFC = 0.01f;
            }
            WORK->value1C00 = 1.0 - sum1C2C / 27.0;
            if (WORK->flagsAA4 & 0x8000000) {
                WORK->value1C00 /= 3.0f;
            }
            if (target->position60.y > WORK->value19EC) {
                WORK->value1C00 *= 0.5f;
            }
            if (WORK->value1C00 > 1.0f) {
                WORK->value1C00 = 1.0f;
            }
            if (WORK->value1C00 < 0.01f) {
                WORK->value1C00 = 0.01f;
            }
        } else {
            WORK->wait1C54--;
        }
        break;
    }

    if (!(WORK->flagsA70 & 0x8000000) && (WORK->flagsA78 & 0x200000)) {
        WORK->value1BFC *= 0.5f;
        if (WORK->value1BFC > 1.0f) {
            WORK->value1BFC = 1.0f;
        }
        if (WORK->value1C00 > 1.0f) {
            WORK->value1C00 = 1.0f;
        }
        if (WORK->value1BFC <= 0.0f) {
            WORK->value1BFC = 0.0f;
        }
        if (WORK->value1C00 <= 0.0f) {
            WORK->value1C00 = 0.0f;
        }
    }
}
