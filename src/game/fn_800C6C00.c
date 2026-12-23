#include "game.h"

/* The words an effect keeps at 0x114 for its own handlers. */
typedef struct EffectData {
    GameVec3 offset;
    u16 delay;
    u8 padE[0x14 - 0xE];
    u16 value14;
} EffectData;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0xA4 - 0x4C];
    u8 stateA4;
    u8 stateA5;
    u8 padA6[0xB4 - 0xA6];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0xEC - 0xD4];
    f32 valueEC;
    u8 padF0[0x114 - 0xF0];
    EffectData data;
} Effect;

typedef struct Player {
    u8 pad0[0x10C4];
    GameVec3 position10C4;
    u8 pad10D0[0x2934 - 0x10D0];
    s16 value2934;
} Player;

void fn_800C49D4(void *);
s32 fn_800C3358(void *, u16);
s32 fn_800C4C4C(void *);

/* State 0 of lbl_80221058. Places the effect in x and y at its offset from Player+0x10C4, with y 20 less, and sets
   state 1. Effects of type 0x152 or 0x153 take valueEC from the player's value2934, no lower than 0; flag 0x1000 is set
   when it is 0 or less. */
void fn_800C6C00(Effect *effect)
{
    Player *player = (Player *)&lbl_802C6280;
    EffectData *data;
    s32 first;
    s32 second;

    fn_800C49D4(effect);
    data = &effect->data;
    first = fn_800C3358(effect, 0x152);
    second = fn_800C3358(effect, 0x153);
    if (first != 0 || second != 0) {
        effect->valueEC = player->value2934;
        if (effect->valueEC <= 0.0f) {
            effect->valueEC = 0.0f;
            effect->flagsD0 |= 0x1000;
        }
    }
    effect->position.x = player->position10C4.x + data->offset.x;
    effect->position.y = player->position10C4.y + data->offset.y - 20.0f;
    effect->stateA4 = 1;
}

/* State 1. Scales valueB4 by valueC4 and places the effect as state 0 does. In this and the following states the end
   flag comes from fn_800C4C4C. */
void fn_800C6CE8(Effect *effect)
{
    Player *player = (Player *)&lbl_802C6280;
    EffectData *data = &effect->data;

    effect->valueB4 *= effect->valueC4;
    effect->position.x = player->position10C4.x + data->offset.x;
    effect->position.y = player->position10C4.y + data->offset.y - 20.0f;
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}

/* State 2. After the delay, lowers valueEC by 3 a call until it is down to the player's value2934, then goes to
   state 1. Flag 0x1000 is set when valueEC reaches 0. */
void fn_800C6D6C(Effect *effect)
{
    Player *player = (Player *)&lbl_802C6280;
    EffectData *data = &effect->data;

    switch (effect->stateA5) {
    case 0:
        effect->stateA5++;
        /* fall through */
    case 1:
        if (data->delay == 0) {
            effect->valueEC -= 3.0f;
            if (effect->valueEC <= player->value2934) {
                effect->stateA5 = 0;
                effect->stateA4 = 1;
                effect->valueEC = player->value2934;
            }
        } else {
            data->delay--;
        }
        if (effect->valueEC <= 0.0f) {
            effect->valueEC = 0.0f;
            effect->flagsD0 |= 0x1000;
        }
        break;
    }
    effect->position.x = player->position10C4.x + data->offset.x;
    effect->position.y = player->position10C4.y + data->offset.y - 20.0f;
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}

/* State 3. Adds 18 to value14; after the delay, takes 3 a call off both value14 and the x offset until value14 is used
   up, then goes to state 1. */
void fn_800C6EC8(Effect *effect)
{
    Player *player = (Player *)&lbl_802C6280;
    EffectData *data = &effect->data;

    switch (effect->stateA5) {
    case 0:
        data->value14 += 0x12;
        effect->stateA5++;
        /* fall through */
    case 1:
        if (data->delay == 0) {
            data->value14 -= 3;
            data->offset.x -= 3.0f;
            if ((s16)data->value14 <= 0) {
                data->offset.x -= (s16)data->value14;
                effect->stateA4 = 1;
                effect->stateA5 = 0;
                data->value14 = 0;
            }
        } else {
            data->delay--;
        }
        break;
    }
    effect->position.x = player->position10C4.x + data->offset.x;
    effect->position.y = player->position10C4.y + data->offset.y - 20.0f;
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}

/* State 4. Scales valueB4 by valueC4, which becomes 0.92 after the delay. */
void fn_800C6FF8(Effect *effect)
{
    EffectData *data = &effect->data;

    switch (effect->stateA5) {
    case 0:
        effect->stateA5++;
        /* fall through */
    case 1:
        if (data->delay == 0) {
            effect->valueC4 = 0.92f;
        } else {
            data->delay--;
        }
        break;
    }
    effect->valueB4 *= effect->valueC4;
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}
