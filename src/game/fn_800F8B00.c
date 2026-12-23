#include "game.h"

typedef struct Matrix8B00 {
    f32 m[3][4];
} Matrix8B00;

void PSMTXIdentity(Matrix8B00 *);
void PSMTXScale(Matrix8B00 *, f32, f32, f32);
void PSMTXTrans(Matrix8B00 *, f32, f32, f32);
void PSMTXRotRad(Matrix8B00 *, s32, f32);
void PSMTXConcat(Matrix8B00 *, Matrix8B00 *, Matrix8B00 *);

/* Writes parent * translation * rotation * scale to out; a NULL vector leaves its part out. With a nonzero
   flag the 3x3 part of parent * translation is replaced by the identity first. */
void fn_800F8B00(Matrix8B00 *out, Matrix8B00 *parent, GameVec3 *position, GameVec3 *rotation, GameVec3 *scale,
                 s32 flag)
{
    Matrix8B00 result;
    Matrix8B00 turnX;
    Matrix8B00 turnY;
    Matrix8B00 turnZ;
    Matrix8B00 turn;
    Matrix8B00 translation;
    Matrix8B00 scaling;

    PSMTXIdentity(&turn);
    PSMTXIdentity(&translation);
    PSMTXIdentity(&scaling);
    if (scale != NULL) {
        PSMTXScale(&scaling, scale->x, scale->y, scale->z);
    }
    if (rotation != NULL) {
        PSMTXRotRad(&turnX, 'x', rotation->x);
        PSMTXRotRad(&turnY, 'y', rotation->y);
        PSMTXRotRad(&turnZ, 'z', rotation->z);
        PSMTXConcat(&turnY, &turnX, &turn);
        PSMTXConcat(&turnZ, &turn, &turn);
    }
    if (position != NULL) {
        PSMTXTrans(&translation, position->x, position->y, position->z);
    }
    if (flag == 0) {
        PSMTXConcat(&turn, &scaling, &result);
        PSMTXConcat(&translation, &result, &result);
        PSMTXConcat(parent, &result, &result);
        *out = result;
    } else {
        PSMTXConcat(&turn, &scaling, &result);
        PSMTXConcat(parent, &translation, &translation);
        translation.m[0][0] = 1.0f;
        translation.m[0][1] = 0.0f;
        translation.m[0][2] = 0.0f;
        translation.m[1][0] = 0.0f;
        translation.m[1][1] = 1.0f;
        translation.m[1][2] = 0.0f;
        translation.m[2][0] = 0.0f;
        translation.m[2][1] = 0.0f;
        translation.m[2][2] = 1.0f;
        PSMTXConcat(&translation, &result, &result);
        *out = result;
    }
}
