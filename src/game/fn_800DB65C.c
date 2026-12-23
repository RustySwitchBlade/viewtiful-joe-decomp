#include "game.h"

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    u8 pad28[0x14];
    s8 shape;
    u8 pad3D[0x23];
} Area;

typedef struct AreaMatrix {
    f32 world[3][4];
    f32 local[3][4];
} AreaMatrix;

#define AREA_MATRICES ((AreaMatrix *)0x805C8000)

s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);
s32 fn_800DE3A8(GameVec3 *point, AreaMatrix *m, GameVec3 *local, GameVec3 *unused, GameVec3 *radius, GameVec3 *out);
s32 fn_800DE4D4(GameVec3 *point, AreaMatrix *m, void *inverse, GameVec3 *extent, GameVec3 *out);

void fn_800DB65C(s32 kind, void *entity, GameVec3 *in, GameVec3 *out)
{
    GameVec3 point;
    GameVec3 local;
    GameVec3 offset;
    s16 count;
    Area *areas;
    AreaMatrix *matrix;
    Area *area;

    fn_800DDBAC(kind, entity, &areas, &count);
    matrix = AREA_MATRICES;
    point = *in;
    for (area = areas; area < areas + count; area++) {
        if (area->flags & 1) {
            switch (area->shape) {
            case 0:
                local.x = 0.0f;
                local.y = 0.0f;
                local.z = 0.0f;
                offset.x = 0.0f;
                offset.y = 0.0f;
                offset.z = 0.0f;
                fn_800DE3A8(&point, matrix, &local, &offset, &area->extent, &point);
                break;
            case 1:
                fn_800DE4D4(&point, matrix, matrix->local, &area->extent, &point);
                break;
            }
            matrix++;
        }
    }
    *out = point;
}
