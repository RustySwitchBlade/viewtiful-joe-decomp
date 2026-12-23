#include "game.h"

typedef struct Vec { f32 x, y, z; } Vec;
typedef struct Packed { s16 x, y, z, pad; } Packed;
typedef struct Info {
    u32 unk0;
    f32 x, y, z;
    u8 data10[0x2E - 0x10];
    u8 shift2E;
} Info;
typedef struct Thing {
    u8 pad0[0x254];
    void *matrix;
} Thing;
void PSMTXTrans(f32 (*)[4], f32, f32, f32);
void PSMTXConcat(void *, void *, void *);
void PSMTXMultVec(void *, Vec *, Vec *);
void fn_800F8B00(void *, void *, s32, void *, s32, s32);

void fn_801A5B34(Thing *thing, Info *info, Vec *out, Packed *in, s32 index)
{
    f32 matrix[3][4];
    Vec *point;
    out[index].x = in[index].x >> info->shift2E;
    point = &out[index];
    point->y = in[index].y >> info->shift2E;
    point->z = in[index].z >> info->shift2E;
    PSMTXTrans(matrix, info->x, info->y, info->z);
    fn_800F8B00(matrix, matrix, 0, info->data10, 0, 0);
    PSMTXConcat(thing->matrix, matrix, matrix);
    PSMTXMultVec(matrix, point, point);
}
