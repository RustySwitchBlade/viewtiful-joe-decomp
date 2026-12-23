#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;

u8 *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800FE8C0(u8 *, int, int);

void fn_800F83C8(u8 *obj)
{
    u8 *child = fn_8009F3C4(-1, 0x6B707, 0xC7, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 2, 0xFF, 0);
    AT(u8 *, obj, 0x808) = child;
    if (child) {
        AT(V3, child, 0x60) = AT(V3, obj, 0x60);
        AT(f32, child, 0x64) = AT(f32, obj, 0x64) - 150.0f;
        AT(u32, child, 0x7A8) &= ~1;
        fn_800FE8C0(obj, 1, 0);
    } else {
        fn_800FE8C0(obj, 2, 0);
    }
}
