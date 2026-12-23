#include "game.h"

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    u8 pad0[0x8];
    f32 value8;
    f32 valueC;
    f32 value10;
    u8 pad14[0x18 - 0x14];
    f32 value18;
    f32 value1C;
    u8 pad20[0x24 - 0x20];
    s16 timer24;
    u8 pad26[0x2A - 0x26];
    s16 timer2A;
    s16 index2C;
    u8 pad2E[0x30 - 0x2E];
    f32 value30;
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
    u8 padA7[0xD0 - 0xA7];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    EffectState state;
} Effect;

/* The fields of lbl_802C6280 read here; GameEntity has no names for them. */
typedef struct PlayerWork {
    u8 pad0[0x28AC];
    s16 value28AC;
    u8 pad28AE[0x2900 - 0x28AE];
    s8 value2900;
    s8 value2901;
} PlayerWork;

/* One record of the array at offset 0x30 of the game's work area. */
typedef struct Record120 {
    u8 pad0[0x92];
    u8 value92;
    u8 pad93;
    u8 value94;
    u8 value95;
    u8 pad96[0x120 - 0x96];
} Record120;

typedef struct GameRecords {
    u8 pad0[0x30];
    Record120 *records30;
} GameRecords;

/* Moves the effect according to stateA6. States 5 to 7 step its position towards value18 and value1C (less value28AC of
   lbl_802C6280 and value30) and its value98 towards 1; state 8 keeps it at that place, offset by value2900 and value2901. */
void fn_800CCF7C(Effect *effect)
{
    EffectState *state = &effect->state;
    PlayerWork *player = (PlayerWork *)&lbl_802C6280;
    Record120 *record = &((GameRecords *)lbl_803381B0)->records30[state->index2C];

    switch (effect->stateA6) {
    case 0:
        if (record->value95 == 1) {
            effect->flagsD0 |= 0x1000;
        }
        effect->stateA6++;
        break;
    case 1:
        effect->position.x += effect->vector58.x;
        if (effect->position.x > state->value34) {
            effect->stateA6++;
        }
        break;
    case 2:
        effect->vector58.x -= 2.0f;
        if (effect->vector58.x < 0.0f) {
            effect->stateA6++;
        }
        break;
    case 3:
        state->timer24++;
        if (record->value92 > 1) {
            if (record->value94 == 17 || record->value94 == 18) {
                state->timer24 = 0;
            } else {
                state->timer24 = 20;
            }
            effect->stateA6++;
        }
        break;
    case 5:
        if (record->value95 == 0) {
            effect->flagsD0 &= ~0x1000;
        }
        state->valueC = state->value18 - effect->position.x;
        state->value10 = state->value1C - effect->position.y - state->value30;
        state->timer24 = 10;
        state->valueC /= 10.0f;
        state->value10 /= 10.0f;
        state->value8 = (effect->value98 - 1.0f) / 10.0f;
        effect->stateA6++;
        /* fallthrough */
    case 6:
        if (--state->timer2A < 0) {
            effect->stateA6++;
        }
        break;
    case 7:
        state->valueC = state->value18 - effect->position.x;
        state->value10 = state->value1C - effect->position.y - player->value28AC - state->value30;
        state->valueC /= state->timer24;
        state->value10 /= state->timer24;
        effect->position.x += state->valueC;
        effect->position.y += state->value10;
        effect->value98 -= state->value8;
        /* fallthrough */
    case 4:
        if (--state->timer24 < 0) {
            effect->stateA6++;
        }
        break;
    case 8:
        effect->position.x = state->value18 + player->value2900;
        effect->position.y = state->value1C - player->value28AC;
        effect->position.y += player->value2901;
        effect->position.y -= state->value30;
        break;
    }
}
