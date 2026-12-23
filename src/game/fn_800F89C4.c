#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void PSMTXRotRad(void *, s32, f32);
void PSMTXConcat(void *, void *, void *);

void fn_800F89C4(void *matrix, GameVec3 *rotation)
{
    f32 turn[3][4];
    PSMTXRotRad(matrix, 'z', rotation->z);
    PSMTXRotRad(turn, 'y', rotation->y);
    PSMTXConcat(matrix, turn, matrix);
    PSMTXRotRad(turn, 'x', rotation->x);
    PSMTXConcat(matrix, turn, matrix);
}
