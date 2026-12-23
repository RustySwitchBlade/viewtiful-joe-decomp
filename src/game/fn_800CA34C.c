#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

void PSVECScale(Vec3 *, Vec3 *, f32);
void PSVECAdd(Vec3 *, Vec3 *, Vec3 *);

void fn_800CA34C(void *effect)
{
    f32 dt = AT(f32, lbl_803381B0, 0x52484);
    Vec3 step;

    if (dt != 1.0f) {
        PSVECScale((Vec3 *)((u8 *)effect + 0x58), &step, dt);
        PSVECAdd((Vec3 *)((u8 *)effect + 0x40), &step, (Vec3 *)((u8 *)effect + 0x40));
    } else {
        PSVECAdd((Vec3 *)((u8 *)effect + 0x40), (Vec3 *)((u8 *)effect + 0x58), (Vec3 *)((u8 *)effect + 0x40));
    }
    AT(f32, effect, 0x5C) += AT(f32, effect, 0x70) * dt;
    if (AT(f32, effect, 0x5C) <= 0.0f) {
        AT(u8, effect, 0xA4) = 2;
    }
    if (AT(f32, effect, 0x44) < AT(f32, effect, 0x364)) {
        AT(f32, effect, 0x44) = AT(f32, effect, 0x50) = AT(f32, effect, 0x364);
        AT(u8, effect, 0xA4) = 2;
        AT(f32, effect, 0x5C) = 0.0f;
    }
    if (AT(f32, effect, 0x40) < 0.0f) {
        AT(f32, effect, 0x40) += dt * 8.0f;
        if (AT(f32, effect, 0x40) > 0.0f) {
            AT(f32, effect, 0x40) = 0.0f;
        }
    }
    if (AT(f32, effect, 0x40) > 0.0f) {
        AT(f32, effect, 0x40) -= dt * 8.0f;
        if (AT(f32, effect, 0x40) < 0.0f) {
            AT(f32, effect, 0x40) = 0.0f;
        }
    }
}
