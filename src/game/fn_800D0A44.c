#include "game.h"
#include "game_entity.h"

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    u8 pad0[0xC];
    f32 valueC;
    f32 value10;
    u8 pad14[0x18 - 0x14];
    f32 value18;
    f32 value1C;
    u8 pad20[0x30 - 0x20];
    f32 value30;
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
    u8 kindA7;
    u8 padA8[0xB4 - 0xA8];
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    EffectState state;
    u8 pad14C[0x230 - 0x14C];
    f32 value230;
    f32 value234;
} Effect;

s32 fn_80129D10(s32, s32);

/* Brings value7C, value230 and value234 down to zero over timer34 frames, waits timer36 frames,
 * then raises value98 and lowers valueB4 every frame. */
void fn_800D0A44(Effect *effect)
{
    EffectState *state = &effect->state;

    switch (effect->stateA6) {
    case 0:
        effect->flagsD0 |= 0x4000;
        state->value30 = effect->value7C / state->timer34;
        state->valueC = effect->value230 / state->timer34;
        state->value10 = effect->value234 / state->timer34;
        effect->stateA6++;
        break;
    case 1:
        effect->value230 -= state->valueC;
        effect->value234 -= state->value10;
        effect->position.x += state->value18;
        effect->position.y += state->value1C;
        effect->value7C -= state->value30;
        if (effect->value7C < 0.0f) {
            effect->value7C = 0.0f;
            if (effect->kindA7 != 0) {
                fn_80129D10(0, 0x75);
            }
            effect->stateA6++;
        }
        break;
    case 2:
        if (--state->timer36 < 0) {
            effect->stateA6++;
        }
        break;
    case 3:
        effect->stateA6++;
        effect->flags10C = 0x1040100;
        break;
    case 4:
        effect->value98 += 0.08f;
        effect->valueB4 *= 0.9f;
        break;
    }
}
