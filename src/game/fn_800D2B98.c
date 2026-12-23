#include "game.h"
#include "game_entity.h"

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 velocity;
    u8 pad64[0x74 - 0x64];
    GameVec3 rotation;
    GameVec3 spin;
    u8 pad8C[0x98 - 0x8C];
    f32 scale;
    f32 scaleSpeed;
    u8 padA0[0xA4 - 0xA0];
    u8 stateA4;
    u8 padA5[0xA8 - 0xA5];
    f32 color[4];
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flags;
} Effect;

void fn_800F89C4(GameMatrix m, GameVec3 rotation);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);
void fn_8019CAC0(void *);

extern void (*lbl_80221220[])(Effect *);

/* Moves the effect along its velocity turned by its rotation, and flags it once it has faded out. */
void fn_800D2B98(Effect *effect)
{
    GameVec3 step;
    GameMatrix matrix;

    fn_800F89C4(matrix, effect->rotation);
    PSMTXMultVec(matrix, &effect->velocity, &step);
    PSVECAdd(&effect->position, &step, &effect->position);
    PSVECAdd(&effect->rotation, &effect->spin, &effect->rotation);
    effect->scale += effect->scaleSpeed;
    effect->color[3] *= effect->valueC4;
    if (effect->color[3] < 1.0f
        || (effect->color[0] < 1.0f && effect->color[1] < 1.0f && effect->color[2] < 1.0f)) {
        effect->flags |= 1;
    }
}

/* Deletes the effect if it was flagged; otherwise runs the handler of its state and deletes it once it has faded out. */
void fn_800D2C80(Effect *effect)
{
    s32 dead = FALSE;

    if (effect->flags & 1) {
        fn_8019CAC0(effect);
        return;
    }
    lbl_80221220[effect->stateA4](effect);
    if (effect->color[3] < 1.0f
        || (effect->color[0] < 1.0f && effect->color[1] < 1.0f && effect->color[2] < 1.0f)) {
        dead = TRUE;
    }
    if (dead) {
        fn_8019CAC0(effect);
    }
}
