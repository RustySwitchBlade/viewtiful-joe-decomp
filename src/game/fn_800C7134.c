#include "game.h"

/* The words an effect keeps at 0x114 for its own handlers. */
typedef struct EffectData {
    u8 pad0[4];
    f32 x;
    f32 y;
    u8 padC[0x14 - 0xC];
    u8 front;
} EffectData;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0xA4 - 0x4C];
    u8 stateA4;
    u8 padA5[0x114 - 0xA5];
    EffectData data;
} Effect;

typedef struct Player {
    u8 pad0[0x28FC];
    s8 offset28FC;
    s8 offset28FD;
    u8 pad28FE[0x2900 - 0x28FE];
    s8 offset2900;
    s8 offset2901;
} Player;

void fn_800C49D4(void *);

/* State 0 of lbl_8022106C. Places the effect at its data's point plus one of two offsets of lbl_802C6280, chosen by
   front, and sets state 1. */
void fn_800C7134(Effect *effect)
{
    Player *player = (Player *)&lbl_802C6280;
    EffectData *data = &effect->data;

    fn_800C49D4(effect);
    if (data->front) {
        effect->position.x = data->x + player->offset28FC;
    } else {
        effect->position.x = data->x + player->offset2900;
    }
    effect->position.y = data->y;
    if (data->front) {
        effect->position.y += player->offset28FD;
    } else {
        effect->position.y += player->offset2901;
    }
    effect->stateA4 = 1;
}
