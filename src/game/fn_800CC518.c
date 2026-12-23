#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    f32 value0;
    f32 value4;
    f32 value8;
    u8 padC[0x10 - 0xC];
    f32 value10;
    u8 pad14[0x24 - 0x14];
    s16 timer24;
    s16 timer26;
    u8 pad28[0x34 - 0x28];
    f32 value34;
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

/* The one field of lbl_802C6280 read here; GameEntity has no name for it. */
typedef struct PlayerWork {
    u8 pad0[0x28AC];
    s16 value28AC;
} PlayerWork;

f64 fn_801B527C(f64);
f64 fn_801B5398(f64);

/* Moves and fades the effect according to stateA6; once stateA6 is above 3, position.y is value10 minus value28AC of
   lbl_802C6280. */
void fn_800CC518(Effect *effect)
{
    EffectState *state = &effect->state;
    PlayerWork *player = (PlayerWork *)&lbl_802C6280;

    switch (effect->stateA6) {
    case 0:
        if (state->value0 > 0.0f) {
            effect->flags10C = 0x1040100;
            state->value8 = 8.5f;
        }
        effect->stateA6++;
        break;
    case 1:
        if (effect->vector58.x < 20.0f) {
            effect->vector58.x += 0.5f;
        }
        effect->position.x += effect->vector58.x;
        if (effect->position.x > state->value34 + 0.0f) {
            effect->stateA6++;
            effect->position.x = state->value34 + 0.0f;
        }
        if (state->value0 > 0.0f) {
            if (effect->valueB4 < 255.0f - state->value8) {
                effect->valueB4 += state->value8;
            }
            state->value4 += 1.0f;
            if (state->value4 > 30.0f) {
                if (effect->valueB4 != 255.0f) {
                    effect->valueB4 = 255.0f;
                }
                effect->flags10C = 0;
            }
        }
        break;
    case 2:
        effect->position.x += effect->vector58.x;
        effect->vector58.x -= 2.0f;
        if (effect->vector58.x < 0.0f) {
            state->value8 = (1.0f - effect->value98) / state->timer24;
            effect->stateA6++;
        }
        if (state->value0 > 0.0f) {
            effect->valueB4 += state->value8;
            state->value4 += 1.0f;
            if (state->value4 > 30.0f) {
                if (effect->valueB4 != 255.0f) {
                    effect->valueB4 = 255.0f;
                }
                effect->flags10C = 0;
            }
        }
        break;
    case 3:
        if (state->value0 > 0.0f) {
            effect->flags10C = 0;
            effect->valueB4 = 255.0f;
        }
        {
            f64 x = effect->position.x;
            f64 y;

            effect->position.x = x + fn_801B527C(100.0f * PI / 180.0f) * 3.0;
            y = effect->position.y;
            effect->position.y = y + fn_801B5398(100.0f * PI / 180.0f) * 3.0;
        }
        effect->value98 += state->value8;
        if (--state->timer24 < 0) {
            state->value10 = effect->position.y;
            effect->stateA6++;
        }
        break;
    case 4:
        if (state->value0 > 0.0f) {
            effect->stateA6++;
        }
        break;
    case 5:
        if (--state->timer26 < 0) {
            if (effect->stateA7 == 0) {
                effect->stateA7 = 1;
            }
            effect->stateA6++;
        }
        break;
    case 6: /* does nothing, but the original's switch counts it */
        break;
    }
    if (effect->stateA6 > 3) {
        effect->position.y = state->value10 - player->value28AC;
    }
}
