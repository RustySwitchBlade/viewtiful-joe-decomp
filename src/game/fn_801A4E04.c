#include "game.h"

typedef struct S16Vec { s16 x, y, z; } S16Vec;
typedef struct Owner {
    u8 pad0[0x28];
    u8 shift28;
    u8 pad29[0x38 - 0x29];
    u16 count38;
} Owner;
typedef struct Shape {
    u32 unk0;
    Owner *owner;
    u8 pad8[0x30 - 0x8];
    S16Vec *base30;
    S16Vec *out34;
    S16Vec *delta38;
    u16 *index3C;
} Shape;
void DCStoreRangeNoSync(void *, u32);
void PPCSync(void);

/* Rebuilds the shape's output points: each is a base point plus one of the delta points,
   picked by index and scaled down by a shift the owner gives. */
void fn_801A4E04(s32 unused, Shape *shape)
{
    s32 i;
    Owner *owner = shape->owner;
    u16 *index = shape->index3C;
    S16Vec *delta = shape->delta38;
    S16Vec *out = shape->out34;
    S16Vec *base = shape->base30;
    for (i = 0; i < owner->count38; i++) {
        out->x = base->x + (delta[index[i]].x >> (13 - owner->shift28));
        out->y = base->y + (delta[index[i]].y >> (13 - owner->shift28));
        out->z = base->z + (delta[index[i]].z >> (13 - owner->shift28));
        base++;
        out++;
    }
    DCStoreRangeNoSync(shape->out34, owner->count38 * 6);
    PPCSync();
}
