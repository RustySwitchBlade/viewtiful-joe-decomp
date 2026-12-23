#include "game.h"

typedef GameVec3 Vec;

/* The fields of the cloth work (see fn_801A5F10.c) that this file touches. */
typedef struct ClothWork {
    u8 pad0[0x3C];
    f32 *lengths;   /* 0x3C: four per vertex */
    u8 pad40[4];
    f32 high44;     /* limits and blend for the four nearest neighbours */
    f32 low48;
    f32 blend4C;
    u8 pad50[4];
    f32 high54;     /* the same for the diagonal ones */
    f32 low58;
    f32 blend5C;
} ClothWork;

typedef struct Owner {
    u8 pad0[0x78];
    f32 scale78;
} Owner;

typedef struct Entity {
    u8 pad0[0x250];
    Owner *owner;
} Entity;

void fn_801A5C4C(Vec *from, Vec *to, Vec *out, f32 base, f32 high, f32 low, f32 blend);

/* Pulls the eight neighbours of the cloth vertex at (col, row), whose index in the doubled
   vertex array is k, to within reach of it, and marks each with flag 8. Neighbours outside
   the grid or with flag 2 are left alone. */
void fn_801A5D70(s16 col, s16 row, s16 cols, s16 rows, s32 k, u32 *vertexFlags, Vec *positions,
                 ClothWork *work, Entity *entity)
{
    s16 colSteps[8] = {0, 0, -1, 1, -1, 1, -1, 1};
    s16 rowSteps[8] = {-1, 1, 0, 0, -1, 1, 1, -1};
    f32 *lengths = work->lengths;
    Owner *owner = entity->owner;
    s16 i;

    for (i = 0; i <= 7; i++) {
        s16 c = col + colSteps[i];
        s16 r = row + rowSteps[i];
        s32 n = (r * cols + c) * 2;
        f32 high;
        f32 low;
        f32 blend;
        f32 length;

        if (vertexFlags[n] & 2) continue;
        if (c < 0 || c >= cols || r < 0 || r >= rows) continue;
        if (i <= 3) {
            high = work->high44;
            low = work->low48;
            blend = work->blend4C;
        } else {
            high = work->high54;
            low = work->low58;
            blend = work->blend5C;
        }
        if (k < n) {
            length = lengths[k * 2 + i / 2] * owner->scale78;
        } else {
            length = lengths[n * 2 + i / 2] * owner->scale78;
        }
        fn_801A5C4C(&positions[k], &positions[n], &positions[n], length, high, low, blend);
        vertexFlags[n] |= 8;
    }
}
