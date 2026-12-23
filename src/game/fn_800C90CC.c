#include "game.h"

/* The part of the effect from 0x114 on. */
typedef struct EffectWork {
    GameVec3 vector0;
    u8 padC[0x10 - 0xC];
    u8 flag10;
    u8 pad11;
    u16 timer12;
} EffectWork;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0xC9 - 0x4C];
    s8 valueC9;
    u8 padCA[0xD6 - 0xCA];
    u8 columnsD6;
    u8 frameD7;
    u8 padD8[0xE0 - 0xD8];
    f32 valueE0;
    f32 valueE4;
    u8 padE8[0xEC - 0xE8];
    f32 valueEC;
    f32 valueF0;
    u8 padF4[0x114 - 0xF4];
    EffectWork work;
} Effect;

/* The fields of lbl_802C6280 read here; GameEntity has no names for them. */
typedef struct PlayerWork {
    u8 pad0[0x28AC];
    s16 value28AC;
    u8 pad28AE[0x2900 - 0x28AE];
    s8 value2900;
    s8 value2901;
} PlayerWork;

/* Restarts the timer, goes one frame back, 9 following 0, and picks the cell for the new frame. */
static inline void previousFrame(Effect *effect, EffectWork *work)
{
    work->timer12 = 0;
    effect->frameD7--;
    if (effect->frameD7 > 9) {
        effect->frameD7 = 9;
    }
    effect->valueE0 = (u8)(effect->frameD7 % effect->columnsD6) * effect->valueEC;
    effect->valueE4 = (effect->frameD7 / effect->columnsD6) * effect->valueF0;
}

/* Keeps the effect at an offset from the player's values, and steps its frame back every 6000, 600 or 60 calls
   by valueC9. */
void fn_800C90CC(Effect *effect)
{
    EffectWork *work = &effect->work;
    PlayerWork *player = (PlayerWork *)&lbl_802C6280;

    effect->position.x = work->vector0.y + player->value2900;
    if (work->flag10 != 0) {
        effect->position.y = work->vector0.z - player->value28AC;
    } else {
        effect->position.y = work->vector0.z + player->value28AC;
    }
    effect->position.y += player->value2901;
    work->timer12++;
    if (effect->valueC9 == 0x10) {
        if (work->timer12 >= 6000) {
            previousFrame(effect, work);
        }
    } else if (effect->valueC9 == 0x11) {
        if (work->timer12 >= 600) {
            previousFrame(effect, work);
        }
    } else if (effect->valueC9 == 0x12) {
        if (work->timer12 >= 60) {
            previousFrame(effect, work);
        }
    }
}
