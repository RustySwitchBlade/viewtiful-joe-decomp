#include "game.h"

typedef struct EffectState {
    f32 value0;
    f32 value4;
} EffectState;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x88 - 0x4C];
    f32 value88;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    f32 value9C;
    f32 valueA0;
    u8 stateA4;
    u8 padA5[0xA8 - 0xA5];
    f32 valueA8;
    f32 valueAC;
    f32 valueB0;
    u8 padB4[0xD0 - 0xB4];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    EffectState state;
} Effect;

void fn_800C49D4(Effect *effect);

/* Sets the effect's starting values and keeps its x and y in its state. */
void fn_800CD89C(Effect *effect)
{
    EffectState *state = &effect->state;

    fn_800C49D4(effect);
    effect->flagsD0 |= 0x4000;
    effect->valueA8 = 128.0f;
    effect->valueAC = 128.0f;
    effect->valueB0 = 128.0f;
    state->value0 = effect->position.x;
    state->value4 = effect->position.y;
    effect->value98 = 0.3f;
    effect->value88 = 351.5625f;
    effect->value9C = 0.01f;
    effect->valueA0 = 1.2f;
    effect->stateA4 = 1;
}
