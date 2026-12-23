#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

void fn_8019CAC0(void *);

void fn_800CE0DC(u8 *effect)
{
    f32 *v = (f32 *)(effect + 0x114);
    switch (effect[0xA7]) {
    case 0:
        AT(Vec3, effect, 0x80) = AT(Vec3, effect, 0x140);
        effect[0xA7]++;
        break;
    case 1:
        AT(f32, effect, 0x98) += v[10];
        if (AT(f32, effect, 0x98) < 1.0f) AT(f32, effect, 0x98) = 1.0f;
        if (AT(f32, effect, 0x98) > 3.0f) effect[0xA7]++;
        if (AT(f32, effect, 0x7C) < 0.0f) effect[0xA7]++;
        break;
    case 2:
        fn_8019CAC0(effect);
        break;
    }
}
