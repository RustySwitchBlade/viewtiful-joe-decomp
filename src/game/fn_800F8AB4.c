#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void PSMTXScale(f32 (*)[4], f32, f32, f32);
void PSMTXConcat(void *, void *, void *);

void fn_800F8AB4(void *matrix, GameVec3 *scale)
{
    f32 scaling[3][4];
    PSMTXScale(scaling, scale->x, scale->y, scale->z);
    PSMTXConcat(matrix, scaling, matrix);
}
