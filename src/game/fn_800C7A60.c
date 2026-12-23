#include "game.h"
#include "game_entity.h"

/* The words an effect keeps at 0x114 for its own handlers. */
typedef struct EffectData {
    u8 pad0[4];
    f32 x;
    f32 y;
    u8 padC[0x10 - 0xC];
    u8 value10;
    u8 pad11[0x1C - 0x11];
} EffectData;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0xD0 - 0x4C];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    EffectData data;
    u8 pad130[0x226 - 0x130];
    u16 value226;
    u8 pad228[0x22C - 0x228];
    u32 flags22C;
} Effect;

typedef struct Player {
    u8 pad0[0x28A8];
    f32 value28A8;
    s16 value28AC;
} Player;

s32 fn_800C4C4C(void *effect);

/* State 1 of lbl_80221080. Sets flag 0x40000 of flags22C and value226 from flagsA8C, scrolls the effect by lbl_802C6280's
   value28A8, wrapping x between -128 and 640, and offsets y by its value28AC. The end flag comes from fn_800C4C4C. */
void fn_800C7A60(Effect *effect)
{
    Player *player = (Player *)&lbl_802C6280;
    EffectData *data = &effect->data;

    if (lbl_803381B0->flagsA8C & 0x02000000) {
        effect->flags22C |= 0x40000;
    } else {
        effect->flags22C &= ~0x40000;
    }
    if (lbl_803381B0->flagsA8C & 0x10000) {
        effect->value226 = 4;
    } else {
        effect->value226 = 2;
    }
    effect->position.x += player->value28A8;
    if (effect->position.x <= -128.0f) {
        effect->position.x = 640.0f;
    } else if (effect->position.x >= 640.0f) {
        effect->position.x = -128.0f;
    }
    if (data->value10) {
        effect->position.y = data->y - player->value28AC;
    } else {
        effect->position.y = data->y + player->value28AC;
    }
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}
