#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern f32 lbl_80338110;
f32 sqrtf(f32);
s32 fn_8009F76C(s32);
f32 fn_800E90EC(GameVec3 *, GameVec3 *);

void fn_80069034(u8 *obj)
{
    u8 *player = (u8 *)&lbl_802C6280;
    s32 near = 0;
    Game *g;

    if (AT(u8, obj, 0x90) > 5) {
        return;
    }
    if (__builtin_fabsf(200.0f - sqrtf(fn_800E90EC((GameVec3 *)(player + 0x60), (GameVec3 *)(obj + 0x60)))) > 200.0f) {
        near = 1;
    }
    if (fn_8009F76C(0x54) > 0) {
        near = 1;
    }
    if (near) {
        AT(f32, obj, 0x9F4) += lbl_80338110;
    } else {
        AT(f32, obj, 0x9F4) -= lbl_80338110;
    }
    if (AT(f32, obj, 0x9F4) > 60.0f) {
        AT(f32, obj, 0x9F4) = 60.0f;
    }
    if (AT(f32, obj, 0x9F4) < 0.0f) {
        AT(f32, obj, 0x9F4) = 0.0f;
    }
    g = lbl_803381B0;
    AT(u32, g, 0xA78) |= 0x800000;
    AT(f32, g, 0x1BC8) = AT(f32, obj, 0x9F4) * 300.0f / 60.0f;
    AT(f32, g, 0x1BB4) = AT(f32, obj, 0x9F4) * 100.0f / 60.0f;
    AT(f32, g, 0x1BA8) = AT(f32, obj, 0x9F4) * 100.0f / 60.0f;
}
