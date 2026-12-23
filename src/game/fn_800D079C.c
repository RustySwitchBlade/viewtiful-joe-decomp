#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    u8 pad0[0x10];
    f32 value10;
    f32 value14;
    f32 value18;
    u8 pad1C[0x30 - 0x1C];
    f32 value30;
    s16 timer34;
    s16 timer36;
} EffectState;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x98 - 0x4C];
    f32 value98;
    u8 pad9C[0xA6 - 0x9C];
    u8 stateA6;
    u8 padA7[0xB4 - 0xA7];
    f32 valueB4;
    u8 padB8[0x10C - 0xB8];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    EffectState state;
} Effect;

f64 fn_801B527C(f64);
f64 fn_801B5398(f64);

/* Moves and fades the effect according to stateA6, much as fn_800CC8A4 does. */
void fn_800D079C(Effect *effect)
{
    EffectState *state = &effect->state;

    switch (effect->stateA6) {
    case 0:
        effect->flags10C = 0x1040100;
        state->value14 = 8.0f;
        effect->stateA6++;
        break;
    case 1:
        if (state->value18 < 20.0f) {
            state->value18 += 0.5f;
        }
        effect->position.x -= state->value18;
        if (effect->position.x < state->value30 + 0.0f) {
            effect->position.x = state->value30 + 0.0f;
            effect->stateA6++;
        }
        effect->valueB4 += state->value14;
        state->value10 += 1.0f;
        if (state->value10 > 30.0f) {
            if (effect->valueB4 != 255.0f) {
                effect->valueB4 = 255.0f;
            }
            effect->flags10C = 0;
        }
        break;
    case 2:
        effect->position.x -= state->value18;
        state->value18 -= 2.0f;
        if (state->value18 < 0.0f) {
            state->value14 = (1.0f - effect->value98) / state->timer34;
            effect->stateA6++;
        }
        effect->valueB4 += state->value14;
        state->value10 += 1.0f;
        if (state->value10 > 30.0f) {
            if (effect->valueB4 != 255.0f) {
                effect->valueB4 = 255.0f;
            }
            effect->flags10C = 0;
        }
        break;
    case 3:
        effect->flags10C = 0;
        effect->valueB4 = 255.0f;
        {
            f64 x = effect->position.x;
            f64 y;

            effect->position.x = x + fn_801B527C(-80.0f * PI / 180.0f) * 3.0;
            y = effect->position.y;
            effect->position.y = y + fn_801B5398(-80.0f * PI / 180.0f) * 3.0;
        }
        effect->value98 += state->value14;
        if (--state->timer34 < 0) {
            effect->stateA6++;
        }
        break;
    case 4:
        if (--state->timer36 < 0) {
            effect->stateA6++;
        }
        break;
    case 5:
        effect->stateA6++;
        effect->flags10C = 0x1040100;
        break;
    case 6:
        effect->value98 += 0.08f;
        effect->valueB4 *= 0.94f;
        break;
    }
}
