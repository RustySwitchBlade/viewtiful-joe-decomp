#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;

void PSVECAdd(V3 *, V3 *, V3 *);
void fn_800EA618(void *, s32, s32);
void fn_800067D0(s8, u32, V3 *, V3 *, V3 *, V3 *, s32, s32);
u8 *fn_800C513C(int type, int a, V3 *pos);

void fn_80079134(u8 *obj)
{
    V3 v;
    u8 *e;
    u8 *o;

    for (e = AT(u8 *, lbl_803381B0, 0xC78); e; e = AT(u8 *, e, 0x784)) {
        if (AT(u8 *, e, 0x250) == obj) {
            PSVECAdd((V3 *)(e + 0x60), (V3 *)(obj + 0x60), (V3 *)(e + 0x60));
            AT(V3, e, 0x184) = AT(V3, e, 0x19C) = AT(V3, e, 0x60);
            AT(u32, e, 0x8C) |= 0x40000;
            fn_800EA618(e + 0x250, 0, 0);
        }
    }
    fn_800067D0(AT(s8, obj, 0x794), AT(u32, obj, 0x8C) & 0x80000, (V3 *)(obj + 0x60), (V3 *)(obj + 0x6C), 0, &v, 0, 0);
    o = fn_800C513C(0x126, 1, &v);
    if (o) {
        AT(f32, o, 0x9C) = 0.2f;
        AT(f32, o, 0x98) = 1.0f;
    }
    AT(u32, obj, 0x7A8) |= 0x80000000;
}
