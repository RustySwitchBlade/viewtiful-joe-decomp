#include "game.h"

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 velocity;
    GameVec3 acceleration;
    u8 pad70[0x7C - 0x70];
    f32 value7C;
    u8 pad80[0xA5 - 0x80];
    u8 countA5;
    u8 padA6[0xC4 - 0xA6];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;
} Effect;

/* The one field of lbl_802C6280 written here; GameEntity has no name for it. */
typedef struct PlayerWork {
    u8 pad0[0x2903];
    u8 value2903;
} PlayerWork;

void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *sum);
Effect *fn_800C5228(s32 id, s32 tag, GameVec3 *position, s32 parent);

/* Moves the effect, starts another one (0x76) at its position every fifth call, and sets flag 1 once its x reaches
   812. */
void fn_800CDBE8(Effect *effect)
{
    PlayerWork *player = (PlayerWork *)&lbl_802C6280;
    Effect *child;

    PSVECAdd(&effect->position, &effect->velocity, &effect->position);
    PSVECAdd(&effect->velocity, &effect->acceleration, &effect->velocity);
    if (effect->countA5 > 3) {
        child = fn_800C5228(0x76, 0, &effect->position, 3);
        if (child != NULL) {
            child->flagsD0 |= 0x4000;
            child->valueC4 = 0.92f;
            child->flags10C = 0x1040100;
            child->flagsD0 &= ~0x2000;
            child->value7C = effect->value7C;
        }
        effect->countA5 = 0;
    } else {
        effect->countA5++;
    }
    if (effect->position.x >= 812.0f) {
        effect->flagsD0 |= 1;
        player->value2903 = 2;
    }
}
