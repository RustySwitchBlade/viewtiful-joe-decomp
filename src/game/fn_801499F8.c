#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_800F4A14(s32, s32);
void fn_8019284C(void *, GameVec3 *);

void fn_801499F8(void *thing)
{
    GameVec3 point;
    void *other;
    if (AT(u32, lbl_803381B0, 0xAB0) & 0x800000) {
        other = fn_800F4A14(0xC9, 0);
        if (other == 0) return;
        point.x = AT(f32, other, 0x184) + 0.0f;
        point.y = AT(f32, other, 0x188) + 50.0f;
        point.z = AT(f32, other, 0x18C) + 0.0f;
        fn_8019284C(thing, &point);
        return;
    }
    AT(f32, thing, 0xA4) = 0.0f;
}
