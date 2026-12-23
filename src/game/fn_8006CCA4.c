#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;

void fn_8006CDBC(u8 *);
void fn_8006D00C(u8 *);
void fn_8006D254(u8 *);
void fn_8006D4AC(u8 *);
void fn_8006D6CC(u8 *);
u8 *fn_8019D610(u32 a, int b);
void PSMTXMultVec(void *, V3 *, V3 *);
void fn_800067D0(s8, u32, V3 *, V3 *, V3 *, V3 *, s32, s32);
void fn_800FE8C0(void *, s32, s32);

void fn_8006CCA4(u8 *obj)
{
    void (*states[5])(u8 *) = {fn_8006CDBC, fn_8006D00C, fn_8006D254, fn_8006D4AC, fn_8006D6CC};
    V3 v;
    u8 *m;

    if (AT(void *, obj, 0x250)) {
        m = fn_8019D610(AT(u32, obj, 0x84), 0);
        v = AT(V3, obj, 0x60);
        PSMTXMultVec(m, &v, &v);
        fn_800067D0(AT(s8, obj, 0x794), AT(u32, obj, 0x8C) & 0x80000, &v, (V3 *)(obj + 0x6C), 0, &v, 0, 0);
        v.y -= AT(f32, obj, 0x64);
        fn_800FE8C0(AT(void *, obj, 0x250), 1, 1);
    }
    states[AT(u8, obj, 0x94) - 0x1F](obj);
    AT(u32, obj, 0x7A8) |= 0x80000000;
}
