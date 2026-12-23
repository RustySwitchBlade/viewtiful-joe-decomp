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
    u8 pad2CA[0x7C8 - 0x2CA];
};
int fn_800EAA5C(Thing **, u32, int);
s32 fn_8009FCA0(Thing *, s32);
void PSMTXMultVec(void *, Vec *, Vec *);
s32 fn_800D31B8(Vec *, s32);
s32 fn_801A497C(Thing *, s32);
void fn_800D3268(void *, s32, s32, s32);


void fn_801A44C0(void)
{
    Vec pos;
    u32 i;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xA80) & 0x8000) return;
    for (i = 0; i < *(u32 *)((u8 *)lbl_803381B0 + 0x40); i++) {
        Thing *thing = &(*(Thing **)((u8 *)lbl_803381B0 + 0xC))[i];
        s32 id;
        u32 flags;
        if ((thing->flags8C & 5) != 5) continue;
        thing->flags178 &= ~0x40000;
        if (thing->flags8C & 0x80) continue;
        PSMTXMultVec(thing->matrix, &thing->pos, &pos);
        thing->flags178 |= 0x40000;
        if (thing->id2C8 == 0) id = fn_800D31B8(&pos, 1);
        else id = thing->id2C8;
        if (thing->flags178 & 0x800) id = fn_801A497C(thing, -1);
        if (thing->flags178 & 0x1000) id = fn_801A497C(thing, 1);
        flags = thing->flags2C4 | 0x20004;
        if (thing->flags2C4 & 0x40000) flags &= ~0x60000;
        if (thing->flags8C & 0x10) flags |= 0x10000;
        fn_800D3268(&thing->selfB4, thing->valueC4, id, flags);
        thing->selfB4 = thing;
    }
}
