#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

GameEntity *fn_8019D610(u32 id, s32);
f32 fn_800E90A4(GameVec3 *a, GameVec3 *b);
void fn_800CA86C(u8 *effect);

void fn_800CA6F0(u8 *effect)
{
    f32 dt = lbl_803381B0->value52484;
    u8 *life = effect + 0x114;
    GameEntity *target = fn_8019D610(lbl_802C6280.value84, 1);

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
    if (fn_800E90A4((GameVec3 *)(effect + 0x27C), (GameVec3 *)((u8 *)target + 0xA0)) <= 6400.0f) {
        fn_800CA86C(effect);
        AT(u32, effect, 0xD0) &= ~0x20000;
        AT(u32, effect, 0xD0) &= ~0x2000;
        AT(u32, effect, 0x10C) = 0x01040100;
        AT(f32, effect, 0xB4) = 255.0f;
        AT(f32, effect, 0xC4) = 0.96f;
        AT(u8, effect, 0xA4) = 3;
        return;
    }
    AT(f32, life, 0x4) -= dt;
    if (AT(f32, life, 0x4) <= 0.0f) {
        AT(u32, effect, 0xD0) |= 1;
    }
    if (AT(f32, life, 0x4) < 120.0f) {
        AT(u32, effect, 0x10C) = 0x01040100;
        AT(u32, effect, 0xD0) &= ~0x2000;
        AT(f32, effect, 0xB4) = AT(f32, life, 0x4);
    }
}
