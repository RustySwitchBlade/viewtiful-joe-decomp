#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;

s32 fn_8008B6A8(u8 *obj)
{
    if (!(AT(u32, AT(u8 *, obj, 0x109C), 0x8C) & 1) || !(AT(u32, obj, 0x790) & 0x8000000)) {
        AT(u32, obj, 0x8C) |= 0xC0000;
        AT(f32, obj, 0x60) = AT(f32, obj, 0x9E0);
        AT(f32, obj, 0x64) = AT(f32, obj, 0x9E4);
        AT(f32, obj, 0x68) = AT(f32, obj, 0x9E8);
        AT(V3, obj, 0x1B4) = AT(V3, obj, 0x184) = AT(V3, obj, 0x25C) = AT(V3, obj, 0x60);
        if (AT(u8, obj, 0x94) == 0x75) {
            AT(f32, obj, 0x2D4) = AT(f32, obj, 0x9EC) + 50.0f;
        }
        if (AT(u8, obj, 0x94) == 0x9E) {
            AT(f32, obj, 0x2D4) = AT(f32, obj, 0x9EC) + 50.0f;
        }
        if (AT(u8, obj, 0x94) == 0x90) {
            AT(f32, obj, 0x2D4) = AT(f32, obj, 0x9EC) + 50.0f;
        }
        AT(f32, obj, 0x64) = AT(f32, obj, 0x2D4);
        AT(f32, obj, 0x70) = 0.0f;
        AT(f32, obj, 0x194) = 0.0f;
        AT(f32, obj, 0xB0) = 0.0f;
        AT(u8, obj, 0x91) = 0;
        return 0;
    }
    return 1;
}
