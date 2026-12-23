#include "game.h"
#include "game_entity.h"

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    u8 pad0[0xC];
    f32 valueC;
    f32 value10;
    f32 value14;
    GameVec3 value18;
    u8 pad24[0x34 - 0x24];
    s16 timer34;
    s16 timer36;
} EffectState;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x7C - 0x4C];
    f32 value7C;
    u8 pad80[0x98 - 0x80];
    f32 value98;
    u8 pad9C[0xA6 - 0x9C];
    u8 stateA6;
    u8 padA7[0xB4 - 0xA7];
    f32 valueB4;
    u8 padB8[0xCA - 0xB8];
    u8 kindCA;
    u8 padCB[0x10C - 0xCB];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    EffectState state;
    u8 pad14C[0x230 - 0x14C];
    f32 value230;
    f32 value234;
} Effect;

s32 fn_80005378(s32, s32, f32);
s32 fn_80129D10(s32, s32);
void fn_8019CAC0(void *);

/*
 * Runs stateA6: changes valueB4 and value98 for timer34 frames, waits timer36 frames, then moves the effect and
 * deletes it once its position leaves a fixed range.
 */
void fn_800D0E18(Effect *effect)
{
    EffectState *state = &effect->state;

    switch (effect->stateA6) {
    case 0:
        effect->flags10C = 0x1040100;
        state->valueC = 255 / state->timer34;
        state->value10 = (state->value14 - effect->value98) / state->timer34;
        effect->stateA6++;
        break;
    case 1:
        effect->valueB4 *= state->valueC;
        effect->value98 += state->value10;
        if (--state->timer34 < 0) {
            if (effect->kindCA == 1) {
                fn_80129D10(0, 0x77);
            }
            if (effect->kindCA == 1) {
                fn_80005378(2, 10, 20.0f);
            }
            effect->flags10C = 0;
            effect->stateA6++;
        }
        break;
    case 2:
        if (--state->timer36 < 0) {
            effect->flags10C = 0x1040100;
            effect->stateA6++;
        }
        break;
    case 3:
        effect->value230 += state->value18.x;
        effect->value234 += state->value18.y;
        effect->position.x -= state->value18.x;
        effect->position.y -= state->value18.y;
        effect->value7C += state->value18.z;
        effect->valueB4 *= 0.92f;
        if (effect->position.x > 600.0f || effect->position.x < -100.0f
            || effect->position.y > 550.0f || effect->position.y < -100.0f) {
            fn_8019CAC0(effect);
        }
        break;
    }
}
