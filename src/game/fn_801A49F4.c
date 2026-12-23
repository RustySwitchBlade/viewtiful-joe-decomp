#include "game.h"

typedef struct Vec { f32 x, y, z; } Vec;
/* The fields of an object that this file touches. */
typedef struct Thing Thing;
struct Thing {
    u8 pad0[0x60];
    Vec pos;
    u8 pad6C[0x250 - 0x6C];
    Thing *other;
    void *matrix;
    Thing *other258;
};
void PSMTXMultVec(void *, Vec *, Vec *);
s32 fn_800D31B8(Vec *, s32);

s32 fn_801A49F4(Thing *thing, s32 delta)
{
    Vec pos;
    Thing *other = thing->other258;
    s16 id;
    if (other == 0) return 0;
    PSMTXMultVec(other->matrix, &other->pos, &pos);
    id = fn_800D31B8(&pos, 1);
    id += delta;
    if (id < 0) id = 0;
    if (id > 0x415) id = 0x415;
    return id;
}
