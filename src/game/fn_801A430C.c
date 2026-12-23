#include "game.h"

typedef struct Vec { f32 x, y, z; } Vec;
/* The fields of an object that this file touches. */
typedef struct Thing Thing;
struct Thing {
    u8 pad0[0x60];
    Vec pos;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0xB4 - 0x90];
    Thing *selfB4;
    u8 padB8[0xC4 - 0xB8];
    s32 valueC4;
    u8 padC8[0x178 - 0xC8];
    u32 flags178;
    u8 pad17C[0x250 - 0x17C];
    Thing *other;
    void *matrix;
    u8 pad258[0x2C4 - 0x258];
    u32 flags2C4;
    u16 id2C8;
};
int fn_800EAA5C(Thing **, u32, int);
s32 fn_8009FCA0(Thing *, s32);
void PSMTXMultVec(void *, Vec *, Vec *);
s32 fn_800D31B8(Vec *, s32);
s32 fn_801A497C(Thing *, s32);
void fn_800D3268(void *, s32, s32, s32);

/* Refreshes the entries that fn_800D3268 keeps for objects. Clears bit 0x40000 on every
   object of the first list, then for each object of the second list that passes the
   tests: works out its position, marks it with bit 0x40000, takes an id (its own, a new
   one from fn_800D31B8, its partner's, or what fn_801A497C returns) and a set of flags,
   and registers it. */
void fn_801A430C(void)
{
    Thing *list[256];
    Vec pos;
    s32 count, i;
    Thing *thing;
    count = fn_800EA708((GameEntity **)list, 1, 0);
    for (i = 0; i < count; i++) {
        thing = list[i];
        thing->flags178 &= ~0x40000;
    }
    count = fn_800EAA5C(list, 5, 0x80);
    for (i = 0; i < count; i++) {
        Thing *other;
        s32 id;
        u32 flags;
        thing = list[i];
        if (fn_8009FCA0(thing, 4) != 0) continue;
        if ((thing->flags178 & 0x80000) && thing->other != 0 && !(thing->other->flags8C & 4)) continue;
        PSMTXMultVec(thing->matrix, &thing->pos, &pos);
        thing->flags178 |= 0x40000;
        other = thing->other;
        if (thing->id2C8 == 0) id = fn_800D31B8(&pos, 1);
        else id = thing->id2C8;
        if (other != 0 && other->id2C8 != 0) id = other->id2C8;
        if (thing->flags178 & 0x800) id = fn_801A497C(thing, -1);
        if (thing->flags178 & 0x1000) id = fn_801A497C(thing, 1);
        flags = thing->flags2C4 | 2;
        other = thing->other;
        if (thing->flags8C & 0x10) flags |= 0x10000;
        if (other != 0) {
            if (other->flags2C4 & 0x20000) { flags &= ~0x40000; flags |= 0x20000; }
            if (other->flags2C4 & 0x40000) { flags |= 0x40000; flags &= ~0x20000; }
        }
        fn_800D3268(&thing->selfB4, thing->valueC4, id, flags);
        thing->selfB4 = thing;
    }
}
