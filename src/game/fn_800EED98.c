#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_8019C7CC(void *);

void fn_800EED98(u8 *effect)
{
    f32 dt = AT(f32, lbl_803381B0, 0x52484);
    int state = effect[0x91];

    switch ((u8)state) {
    case 0:
        if (AT(u32, effect, 0x790) & 0x40000) {
            AT(f32, effect, 0xA4) = 20.0f;
            AT(f32, effect, 0x70) = 0.7853982f;
            AT(u32, effect, 0x8C) |= 0x10;
            effect[0x91] = state + 1;
        }
        break;
    case 1:
        effect[0x277] -= 4;
        if (effect[0x277] < 4) {
            effect[0x277] = 4;
        }
        AT(f32, effect, 0x68) -= 3.0f;
        AT(f32, effect, 0x74) += 0.17453294f;
        AT(f32, effect, 0xA4) -= dt * 1.8f;
        AT(f32, effect, 0xA4) += dt * 1.2f;
        if (AT(f32, effect, 0xA4) < -22.0f) {
            AT(f32, effect, 0xA4) = -22.0f;
        }
        AT(f32, effect, 0x64) += AT(f32, effect, 0xA4) * dt;
        if (AT(f32, effect, 0x64) < 5.0f) {
            fn_8019C7CC(effect);
        }
        break;
    }
}
