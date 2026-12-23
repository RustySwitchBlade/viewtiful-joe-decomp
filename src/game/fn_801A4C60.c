#include "game.h"

typedef struct S16Vec { s16 x, y, z; } S16Vec;
typedef struct DisplayList {
    u8 pad0[0x20];
    u8 data[1];
} DisplayList;
typedef struct Owner {
    u8 pad0[0x1C];
    DisplayList *list1C;
    u8 pad20[0x28 - 0x20];
    u8 shift28;
} Owner;
typedef struct Shape {
    u32 unk0;
    Owner *owner;
    u8 pad8[0x30 - 0x8];
    S16Vec *base30;
} Shape;

/* Writes the first points of the shape's display list, scaled down by the shift the owner
   gives, to `out` (four at most). Returns the number of points the list has. */
s16 fn_801A4C60(Shape *shape, GameVec3 *out)
{
    u32 i;
    Owner *owner = shape->owner;
    S16Vec *base = shape->base30;
    u8 *data = owner->list1C->data;
    u16 count = *(u16 *)(data + 1);

    data += 3;
    for (i = 0; i < count && i < 4; i++) {
        u32 index = *(u16 *)data;

        out->x = base[index].x >> owner->shift28;
        out->y = base[index].y >> owner->shift28;
        out->z = base[index].z >> owner->shift28;
        out++;
        data += 6;
    }
    return count;
}
