#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

extern void (*lbl_8022118C[])(void *);
void fn_800C5758(void *);

void fn_800CDE1C(u8 *effect)
{
    f32 *v = (f32 *)(effect + 0x114);
    if (effect[0xA4] == 0) {
        AT(u32, effect, 0xD0) |= 0x4000;
        v[3] = AT(f32, effect, 0x40) + AT(f32, effect, 0x230);
        v[4] = AT(f32, effect, 0x44) + AT(f32, effect, 0x234);
        AT(Vec3, effect, 0x12C) = AT(Vec3, effect, 0x230);
    }
    AT(f32, effect, 0x40) = v[3] - AT(f32, effect, 0x98) * v[6];
    AT(f32, effect, 0x44) = v[4] - AT(f32, effect, 0x98) * v[7];
    AT(f32, effect, 0x230) = v[3] - AT(f32, effect, 0x40);
    AT(f32, effect, 0x234) = v[4] - AT(f32, effect, 0x44);
    fn_800C5758(effect);
    lbl_8022118C[effect[0xA5]](effect);
}
