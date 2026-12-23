#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    u8 pad0[0xC];
    f32 valueC;
    f32 value10;
    u8 pad14[0x18 - 0x14];
    f32 value18;
    u8 pad1C[0x34 - 0x1C];
    s16 timer34;
    s16 timer36;
    s16 timer38;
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

void fn_8019CAC0(Effect *effect);
f64 fn_801B527C(f64);
f64 fn_801B5398(f64);

/* Raises valueB4 to 255 and value98 to 1.5 over timer34 frames, waits, then moves the effect until its x leaves
 * the range -300 to 800. */
void fn_800D0BEC(Effect *effect)
{
    EffectState *state = &effect->state;

    switch (effect->stateA6) {
    case 0:
        effect->flags10C = 0x1040100;
        state->valueC = 255.0f / state->timer34;
        state->value10 = (1.5f - effect->value98) / state->timer34;
        effect->stateA6++;
        break;
    case 1:
        if (effect->valueB4 < 255.0f - state->valueC) {
            effect->valueB4 += state->valueC;
        }
        effect->value98 += state->value10;
        if (--state->timer34 < 0) {
            effect->flags10C = 0;
            effect->stateA6++;
        }
        break;
    case 2:
        if (--state->timer36 < 0) {
            effect->stateA6++;
        }
        break;
    case 3:
        if (--state->timer38 < 0) {
            effect->stateA6++;
        }
        if (state->value18 > 0.0f) {
            f64 x = effect->position.x;
            f64 y;

            effect->position.x = x + fn_801B527C(100.0f * PI / 180.0f) * 4.0;
            y = effect->position.y;
            effect->position.y = y + fn_801B5398(100.0f * PI / 180.0f) * 4.0;
        } else {
            f64 x = effect->position.x;
            f64 y;

            effect->position.x = x + fn_801B527C(-80.0f * PI / 180.0f) * 4.0;
            y = effect->position.y;
            effect->position.y = y + fn_801B5398(-80.0f * PI / 180.0f) * 4.0;
        }
        break;
    case 4:
        effect->position.x += state->value18;
        if (effect->position.x > 800.0f || effect->position.x < -300.0f) {
            fn_8019CAC0(effect);
        }
        break;
    }
}
