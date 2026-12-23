#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;

u8 *fn_800C513C(int type, int a, V3 *pos);
void fn_800C52FC(u8 *object, u32 flags, int a, int b, int c, f32 x, f32 y, f32 z, f32 w);

void fn_8013EC9C(s32 type, f32 scale, s32 x, s32 y, s32 z, u16 id, s32 colour, s32 unused)
{
    V3 pos;
    u8 *obj;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    obj = fn_800C513C(type, 0x34, &pos);
    if (obj) {
        AT(u16, obj, 0x120) = id;
        AT(u32, obj, 0xD0) |= 0x20;
        fn_800C52FC(obj, 0x8000, 0x60, (u8)colour, 0, 1.0f, scale, 1.0f, 0.0f);
    }
}
