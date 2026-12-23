#include "game.h"
#include "game_entity.h"

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    u8 pad0[0x1C];
    f32 value1C;
    u8 pad20[0x2C - 0x20];
    s16 index2C;
    u8 pad2E[0x30 - 0x2E];
    f32 value30;
} EffectState;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x98 - 0x4C];
    f32 value98;
    u8 pad9C[0xA5 - 0x9C];
    u8 stateA5;
    u8 padA6;
    u8 stateA7;
    u8 padA8[0xB4 - 0xA8];
    f32 valueB4;
    u8 padB8[0xC9 - 0xB8];
    s8 kindC9;
    u8 padCA[0xD0 - 0xCA];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    EffectState state;
} Effect;

/* Records of the table at offset 0x30 of the game's work area. */
typedef struct Record {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0x95 - 0x92];
    u8 state95;
    u8 pad96[0x120 - 0x96];
} Record;

/* The fields of the game's work area read here; Game has no name for the first and the last. */
typedef struct EffectGame {
    u8 pad0[0x30];
    Record *records30;
    u8 pad34[0xA70 - 0x34];
    u32 flagsA70;
    u8 padA74[0xA88 - 0xA74];
    u32 flagsA88;
} EffectGame;

/* The fields of lbl_802C6280 read here; GameEntity has no name for value28AC. */
typedef struct PlayerWork {
    u8 pad0[0xFA8];
    GameEntity *targetFA8;
    u8 padFAC[0x28AC - 0xFAC];
    s16 value28AC;
} PlayerWork;

#define GAME ((EffectGame *)lbl_803381B0)

s32 fn_800C4C4C(Effect *);
void fn_800CC518(Effect *);
void fn_800CC8A4(Effect *);
void fn_800CCB94(Effect *);
void fn_800CCDFC(Effect *);
void fn_800CCE00(Effect *);
void fn_800CCE88(Effect *);
void fn_800CCF10(Effect *);
void fn_800CCF7C(Effect *);
void fn_800CD2B0(Effect *);

/* Runs the handlers for stateA5 and kindC9, then fades the effect according to stateA7. */
void fn_800CC1F0(Effect *effect)
{
    EffectState *state = &effect->state;
    PlayerWork *player = (PlayerWork *)&lbl_802C6280;
    Record *record = &GAME->records30[state->index2C];

    switch (effect->stateA5) {
    case 0:
        if (record->state95 == 1) {
            effect->flagsD0 |= 0x1000;
        }
        fn_800CC518(effect);
        if (GAME->flagsA88 & 0x100000) {
            if (effect->stateA7 == 0) {
                effect->stateA7 = 1;
            }
        }
        break;
    case 1:
        fn_800CC8A4(effect);
        break;
    case 2:
        fn_800CCB94(effect);
        break;
    case 3:
        if (record->state95 == 1) {
            effect->flagsD0 |= 0x1000;
        }
        fn_800CCF7C(effect);
        if (GAME->flagsA88 & 0x100000) {
            if (effect->stateA7 == 0) {
                effect->stateA7 = 1;
            }
        }
        break;
    case 5:
        if (record->state95 == 1) {
            effect->flagsD0 |= 0x1000;
        }
        if (GAME->flagsA88 & 0x100000) {
            if (effect->stateA7 == 0) {
                effect->stateA7 = 1;
            }
        }
        effect->position.y = state->value1C - player->value28AC;
        effect->position.y -= state->value30;
        break;
    }

    switch (effect->kindC9) {
    case 0x31:
        fn_800CCE00(effect);
        break;
    case 0x1C:
        fn_800CCE88(effect);
        break;
    case 0x1D:
        fn_800CCF10(effect);
        break;
    case 0x1B: /* the original's switch has one more case below 0x1C with the default's code; its value is not known */
    default:
        fn_800CCDFC(effect);
        break;
    }
    fn_800CD2B0(effect);

    if (!(record->flags8C & 2) && effect->stateA5 != 2) {
        if (effect->stateA7 == 0) {
            effect->stateA7 = 1;
        }
    }

    switch (effect->stateA7) {
    case 0:
        if (GAME->flagsA70 & 0x4000) {
            effect->stateA7 = 1;
        }
        if (record->state91 > 5) {
            if (player->targetFA8 != NULL) {
                effect->flags10C = 0x1040100;
                if (effect->valueB4 >= 4.0f) {
                    effect->valueB4 -= 4.0f;
                }
            } else if (effect->valueB4 <= 251.0f) {
                effect->valueB4 += 4.0f;
            } else {
                effect->flags10C = 0;
            }
        }
        break;
    case 1:
        effect->flags10C = 0x1040100;
        effect->stateA7++;
        break;
    case 2:
        effect->value98 += 0.08f;
        effect->valueB4 *= 0.94f;
        break;
    }
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}
