#include "game.h"

typedef struct Matrix {
    f32 m[3][4];
} Matrix;

typedef struct Area {
    u32 flags;
    GameVec3 center;
    GameVec3 rotation;
    u8 pad1C[0x2C - 0x1C];
    Matrix *matrix;
    s32 index30;
    u8 pad34[0x60 - 0x34];
} Area;

typedef struct AreaMatrix {
    Matrix world;
    Matrix local;
} AreaMatrix;

#define AREA_MATRICES ((AreaMatrix *)0x805C8000)

s32 fn_800DDBAC(s32 kind, void *entity, Area **areas, s16 *count);
Matrix *fn_8019D610(u32 model, s32 index);
void fn_800F8B00(Matrix *out, Matrix *parent, GameVec3 *position, GameVec3 *rotation, GameVec3 *scale, s32 flag);
void PSMTXInverse(Matrix *in, Matrix *out);

/*
 * Stores the world matrix and its inverse for each active area of an entity's list, in the order fn_800DB65C reads
 * them. An area with index30 -2 takes the matrix of the entity at 0x250 instead of its own when that has flag 0x2000000.
 */
void fn_800DB468(s32 kind, GameEntity *entity)
{
    GameVec3 position;
    GameVec3 rotation;
    Matrix parent;
    s16 count;
    Area *areas;
    AreaMatrix *matrix;
    GameEntity *holder;
    Area *area;

    fn_800DDBAC(kind, entity, &areas, &count);
    matrix = AREA_MATRICES;
    holder = (GameEntity *)entity->unk250;
    for (area = areas; area < areas + count; area++) {
        if (area->flags & 1) {
            position = area->center;
            rotation = area->rotation;
            parent = *area->matrix;
            if ((holder->flags178 & 0x2000000) && area->index30 == -2) {
                parent = *fn_8019D610(holder->value84, 0);
                position.x += 0.0f;
                position.y -= 50.0f;
                position.z += 0.0f;
            }
            fn_800F8B00(&matrix->world, &parent, &position, &rotation, NULL, 0);
            PSMTXInverse(&matrix->world, &matrix->local);
            matrix++;
        }
    }
}
