#include "game.h"

/* One of the four 0x44-byte records at Game+0x1CBC. */
typedef struct Record44 {
    u32 flags;
    GameVec3 start4;
    GameVec3 end10;
    GameVec3 start1C;
    GameVec3 end28;
    f32 value34;
    f32 period38;
    f32 timer3C;
    f32 time40;
} Record44;

/* The Game fields this function uses. */
typedef struct Work {
    u8 pad0[0x19E8];
    GameVec3 position19E8;
    u8 pad19F4[0x1AA0 - 0x19F4];
    GameVec3 offset1AA0;
    GameVec3 offset1AAC;
    GameVec3 position1AB8;
    u8 pad1AC4[0x1CBC - 0x1AC4];
    Record44 records1CBC[4];
    u8 pad1DCC[0x52484 - 0x1DCC];
    f32 value52484;
} Work;
#define WORK ((Work *)lbl_803381B0)

typedef f32 Matrix[3][4];

f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
s32 fn_8019D630(void);
void PSMTXRotRad(Matrix m, char axis, f32 rad);
void PSMTXMultVec(Matrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECSubtract(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void PSVECScale(GameVec3 *in, GameVec3 *out, f32 scale);

/* Clears the two vectors at Game+0x1AA0 and Game+0x1AAC, picks the active record with the largest value34, advances its
   timers and sets the two vectors from it. The i >= 0 test is always true; the original has it too. */
void fn_80005530(void)
{
    GameVec3 v;
    Matrix rotY;
    Matrix rotZ;
    Record44 *record;
    Record44 *best;
    f32 step;
    f32 max;
    f32 time;
    f32 angle;
    s16 i;

    step = WORK->value52484;
    WORK->offset1AA0.x = 0.0f;
    WORK->offset1AA0.y = 0.0f;
    WORK->offset1AA0.z = 0.0f;
    WORK->offset1AAC.x = 0.0f;
    WORK->offset1AAC.y = 0.0f;
    WORK->offset1AAC.z = 0.0f;
    step *= 2.0f;
    if (step >= 1.0f) step = 1.0f;
    best = 0;
    max = 0.0f;
    for (i = 0; i <= 3; i++) {
        record = &WORK->records1CBC[i];
        if ((record->flags & 1) && max <= record->value34) {
            best = record;
            max = record->value34;
        }
    }
    if (best != 0 && i >= 0) {
        if (best->timer3C > 0.0f) {
            best->timer3C -= step;
            if (best->timer3C <= 1.1920929e-7f) {
                best->flags = 0;
                best->value34 = 0.0f;
                best->period38 = 0.0f;
            }
        }
        if (best->period38 == 0.0f) {
            best->flags = 0;
        } else {
            if (best->time40 >= best->period38 * 2.0f) {
                v.x = best->value34;
                v.y = 0.0f;
                v.z = 0.0f;
                angle = fn_800E91BC(&WORK->position19E8, &WORK->position1AB8);
                PSMTXRotRad(rotZ, 'z', (f32)(fn_8019D630() * 10 % 360) * 3.1415927f / 180.0f);
                PSMTXRotRad(rotY, 'y', angle);
                PSMTXMultVec(rotZ, &v, &v);
                PSMTXMultVec(rotY, &v, &v);
                PSVECAdd(&v, &best->start4, &best->end10);
                PSVECAdd(&v, &best->start1C, &best->end28);
                best->time40 = 0.0f;
            }
            best->time40 += step;
            time = best->time40;
            if (time > best->period38) time = best->period38 * 2.0f - time;
            PSVECSubtract(&best->end10, &best->start4, &v);
            PSVECScale(&v, &v, time / best->period38);
            WORK->offset1AA0 = v;
            PSVECSubtract(&best->end28, &best->start1C, &v);
            PSVECScale(&v, &v, time / best->period38);
            WORK->offset1AAC = v;
        }
    }
}
