#include "game.h"
#include "game_entity.h"

/* The words an effect keeps at 0x114 for its own handlers. */
typedef struct EffectData {
    u8 pad0[4];
    f32 x;
    f32 y;
    u8 padC[0x10 - 0xC];
    u8 value10;
    u8 value11;
    u8 pad12[0x1C - 0x12];
} EffectData;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x74 - 0x4C];
    GameVec3 rotation;
    GameVec3 vector80;
    u8 pad8C[0xA4 - 0x8C];
    u8 stateA4;
    u8 stateA5;
    u8 padA6[0xB4 - 0xA6];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x114 - 0x110];
    EffectData data;
} Effect;

typedef struct Player {
    u8 pad0[0x28AC];
    s16 value28AC;
    u8 pad28AE[0x2900 - 0x28AE];
    s8 offset2900;
    s8 offset2901;
} Player;

void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
s32 fn_800C4C4C(void *effect);
void fn_800C49D4(void *effect);
void fn_800FE1A8(void *effect);

/* State 0 of lbl_80221078. Places the effect at its data's point plus lbl_802C6280's offsets. When flagsAA4 has one of
   the 0x49000000 flags it clears valueB4 and goes to state 1; else valueB4 is 255. */
void fn_800C7548(Effect *effect)
{
    Player *player = (Player *)&lbl_802C6280;
    EffectData *data = &effect->data;

    fn_800C49D4(effect);
    PSVECAdd(&effect->rotation, &effect->vector80, &effect->rotation);
    effect->position.x = data->x + player->offset2900;
    if (data->value10) {
        effect->position.y = data->y - player->value28AC;
    } else {
        effect->position.y = data->y + player->value28AC;
    }
    effect->position.y += player->offset2901;
    if (data->value11) {
        fn_800FE1A8(effect);
    }
    if (lbl_803381B0->flagsAA4 & 0x49000000) {
        effect->value10C = 0x01040100;
        effect->flagsD0 |= 0x1000;
        if (effect->flagsD0 & 0x2000) {
            effect->valueC4 = 0.8f;
        } else {
            effect->valueC4 = 0.95f;
        }
        effect->valueB4 *= effect->valueC4; /* overwritten at once; kept because the 0.0f's register depends on it */
        effect->valueB4 = 0.0f;
        effect->stateA4 = 1;
    } else {
        effect->flagsD0 &= ~0x1000;
        effect->value10C = 0x100;
        effect->valueB4 = 255.0f;
        effect->stateA4 = 0;
    }
}

/* State 1 of lbl_80221078. Places the effect as state 0 does. stateA5 follows the 0x49000000 flags of flagsAA4: while it
   is 0 valueB4 grows by 16 up to 255, else valueB4 is scaled by valueC4. The end flag comes from fn_800C4C4C. */
void fn_800C76F4(Effect *effect)
{
    Player *player = (Player *)&lbl_802C6280;
    EffectData *data = &effect->data;

    PSVECAdd(&effect->rotation, &effect->vector80, &effect->rotation);
    effect->position.x = data->x + player->offset2900;
    if (data->value10) {
        effect->position.y = data->y - player->value28AC;
    } else {
        effect->position.y = data->y + player->value28AC;
    }
    effect->position.y += player->offset2901;
    if (data->value11) {
        fn_800FE1A8(effect);
    }
    if (effect->stateA5 == 0) {
        if (lbl_803381B0->flagsAA4 & 0x49000000) {
            effect->stateA5++;
        }
        effect->valueB4 += 16.0f;
        if (effect->valueB4 >= 255.0f) {
            effect->valueB4 = 255.0f;
            effect->value10C = 0x100;
        }
        effect->flagsD0 &= ~0x1000;
    } else {
        if (!(lbl_803381B0->flagsAA4 & 0x49000000)) {
            effect->stateA5 = 0;
        }
        effect->value10C = 0x01040100;
        if (effect->flagsD0 & 0x2000) {
            effect->valueC4 = 0.8f;
        } else {
            effect->valueC4 = 0.95f;
        }
        effect->valueB4 *= effect->valueC4;
        if (effect->valueB4 < 1.0f) {
            effect->flagsD0 |= 0x1000;
        }
    }
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}
