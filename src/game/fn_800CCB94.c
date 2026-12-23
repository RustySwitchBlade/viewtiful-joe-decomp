#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    f32 value0;
    u8 pad4[0xC - 0x4];
    f32 valueC;
    u8 pad10[0x26 - 0x10];
    s16 timer26;
} EffectState;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    u8 pad64[0x98 - 0x64];
    f32 value98;
    u8 pad9C[0xA6 - 0x9C];
    u8 stateA6;
    u8 stateA7;
    u8 padA8[0xB4 - 0xA8];
    f32 valueB4;
    u8 padB8[0x10C - 0xB8];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    EffectState state;
} Effect;

f64 fn_801B527C(f64);
f64 fn_801B5398(f64);

/* By stateA6: fades and scales the effect in, waits, then moves it by 4 per call at 100 or -80 degrees (by the sign of
   vector58.x) and finally by vector58.x along x, setting stateA7 from 0 to 1 once x is past 800 or -300. */
void fn_800CCB94(Effect *effect)
{
    EffectState *state = &effect->state;

    switch (effect->stateA6) {
    case 0:
        effect->flags10C = 0x1040100;
        state->value0 = 255.0f / state->timer26;
        state->valueC = (1.5f - effect->value98) / state->timer26;
        effect->stateA6++;
        break;
    case 1:
        if (effect->valueB4 < 255.0f - state->value0) {
            effect->valueB4 += state->value0;
        }
        effect->value98 += state->valueC;
        if (--state->timer26 <= 0) {
            state->timer26 = 30;
            effect->flags10C = 0;
            effect->stateA6++;
        }
        break;
    case 2:
        if (--state->timer26 < 0) {
            state->timer26 = 4;
            effect->stateA6++;
        }
        break;
    case 3:
        if (--state->timer26 < 0) {
            effect->stateA6++;
        }
        if (effect->vector58.x > 0.0f) {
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
        effect->position.x += effect->vector58.x;
        if (effect->position.x > 800.0f || effect->position.x < -300.0f) {
            if (effect->stateA7 == 0) {
                effect->stateA7 = 1;
            }
        }
        break;
    }
}
