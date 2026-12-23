#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8011B5E0(u8 **effects, s16 id, f32 r, f32 g, f32 b, f32 a)
{
    s32 i;
    for (i = 0; i < 15; i++) {
        u8 *effect = *effects++;
        if (effect == 0) continue;
        AT(f32, effect, 0xA8) = r;
        AT(f32, effect, 0xAC) = g;
        AT(f32, effect, 0xB0) = b;
        AT(f32, effect, 0xB4) = a;
        if (a < 255.0f) {
            AT(u32, effect, 0x10C) = 0x01040100;
        } else {
            AT(u32, effect, 0x10C) = 0;
        }
        AT(s16, effect, 0x226) = id;
        if (AT(u16, effect, 0x222) == 0x3A2 || AT(u16, effect, 0x222) == 0x34C) {
            if (AT(f32, effect, 0xA8) != 128.0f && AT(f32, effect, 0xAC) != 128.0f
                && AT(f32, effect, 0xB0) != 128.0f) {
                AT(f32, effect, 0xA8) = 255.0f;
                AT(f32, effect, 0xAC) = 255.0f;
                AT(f32, effect, 0xB0) = 255.0f;
            }
        }
    }
}
