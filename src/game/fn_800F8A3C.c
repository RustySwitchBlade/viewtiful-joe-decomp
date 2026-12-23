#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void PSMTXRotRad(void *, s32, f32);
void PSMTXConcat(void *, void *, void *);

void fn_800F8A3C(void *matrix, GameVec3 *rotation)
{
    f32 turn[3][4];
    PSMTXRotRad(matrix, 'y', rotation->y);
    PSMTXRotRad(turn, 'x', rotation->x);
    PSMTXConcat(matrix, turn, matrix);
    PSMTXRotRad(turn, 'z', rotation->z);
    PSMTXConcat(matrix, turn, matrix);
}
