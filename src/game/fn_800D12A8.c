#include "game.h"
#include "game_entity.h"

/* The state this effect keeps behind the common object header. */
typedef struct EffectState {
    u8 pad0[0x14];
    f32 value14;
    u8 pad18[0x34 - 0x18];
    s16 timer34;
    u8 pad36[0x3C - 0x36];
    GameEntity *owner; /* when 0, lbl_802C6280 is used instead */
    s32 value40;
} EffectState;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    u8 pad64[0x88 - 0x64];
    f32 value88;
    u8 pad8C[0x98 - 0x8C];
    f32 value98;
    u8 pad9C[0xA4 - 0x9C];
    u8 stateA4;
    u8 padA5;
    u8 stateA6;
    u8 padA7[0xB4 - 0xA7];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xCA - 0xC8];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    EffectState state;
    u8 pad158[0x22C - 0x158];
    u32 flags22C;
    u8 pad230[0x264 - 0x230];
    GameVec3 position264;
} Effect;

void fn_800C5758(Effect *);
Effect *fn_800C503C(s32, s32, s32, s32);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

/* While flagsA8C bit 0x8000 is clear and valueCA is 1, creates an object of type 0x12F on every call, plus one more on
   the first call; sets that bit once timer34 is negative. While the bit is set, stateA6 steps the effect's own values
   instead. */
void fn_800D12A8(Effect *effect)
{
    EffectState *state = &effect->state;
    GameEntity *player = &lbl_802C6280;
    GameEntity *owner = state->owner;
    Effect *child;
    s16 i;

    if (effect->stateA4 == 0) {
        if (effect->valueCA == 1) {
            lbl_803381B0->flagsA8C &= ~0x8000;
            if (owner == 0) {
                child = fn_800C503C(0x12F, 0x2B, player->value84, 6);
            } else {
                child = fn_800C503C(0x12F, 0x2B, owner->value84, state->value40);
            }
            if (child != 0) {
                EffectState *childState = &child->state;

                if (owner == 0) {
                    child->position.x = -19.0f;
                    child->position.z = -4.0f;
                    child->position.y = 3.0f;
                }
                child->valueCA = 0;
                child->value88 = -0.03f;
                child->value98 = effect->value98;
                childState->timer34 = state->timer34;
                child->flags10C = 0x1040100;
            }
        }
        effect->flagsD0 |= 8;
        effect->flags22C |= 0x40000;
        if (effect->valueCA != 2) {
            effect->valueD4 = -1;
        }
    }
    fn_800C5758(effect);
    if (effect->valueCA != 2) {
        if (!(lbl_803381B0->flagsA8C & 0x8000)) {
            effect->valueB4 = 160.0f;
            if (effect->valueCA == 1) {
                for (i = 0; i < 1; i++) {
                    GameVec3 position = effect->position264; /* never read, but the original makes the copy */

                    if (owner == 0) {
                        child = fn_800C503C(0x12F, 0x2B, player->value84, 6);
                    } else {
                        child = fn_800C503C(0x12F, 0x2B, owner->value84, state->value40);
                    }
                    if (child != 0) {
                        if (owner == 0) {
                            child->position.x = -19.0f;
                            child->position.z = -4.0f;
                            child->position.y = 3.0f;
                        }
                        child->value98 = fn_8019D6A4() * 0.6f * effect->value98;
                        if (child->value98 == 0.0f) {
                            child->value98 = effect->value98 * 0.05f;
                        }
                        child->vector58.z = fn_8019D704() * 4.5f * effect->value98 + child->value98;
                        child->vector58.x = fn_8019D704() * 4.5f * effect->value98 + child->value98;
                        child->vector58.y = fn_8019D704() * 4.5f * effect->value98 + child->value98;
                        if ((fn_8019D630() & 1) || child->value98 > effect->value98 * 0.2f) {
                            child->flags10C = 0x1040100;
                        }
                        child->valueC4 = 0.9f;
                        child->value88 = fn_8019D704() * 10.0f;
                        child->valueCA = 2;
                        child->flagsD0 |= 0x4000;
                    }
                }
                if (effect->valueCA == 1 && state->timer34 < 0) {
                    lbl_803381B0->flagsA8C |= 0x8000;
                }
            }
        } else {
            switch (effect->stateA6) {
            case 0:
                effect->flags10C = 0x1040100;
                state->value14 = effect->value98;
                effect->stateA6++;
                break;
            case 1:
                effect->value88 += effect->value88 * 0.3f;
                effect->value98 += 0.04f;
                effect->valueC4 = 0.9f;
                break;
            }
        }
    }
}
