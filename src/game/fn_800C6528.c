#include "game.h"

typedef struct Effect {
    u8 pad0[0xA4];
    u8 stateA4;
    u8 padA5[0xB4 - 0xA5];
    f32 valueB4;
    u8 padB8[0xD4 - 0xB8];
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 value10C;
    u8 pad110[0x114 - 0x110];
    u8 work114[0x10];
} Effect;

/* The part of the effect from 0x114 on. */
typedef struct EffectWork {
    u8 pad0[8];
    f32 value8;
    s32 valueC;
} EffectWork;

void fn_800C49D4(void *);
u32 fn_8019D630(void);

/* Sets the effect up for its next state, or for state 2 with a random valueD4 when valueC is set. */
void fn_800C6528(Effect *effect)
{
    EffectWork *work = (EffectWork *)effect->work114;

    fn_800C49D4(effect);
    effect->value10C = 0x01040100;
    work->value8 = 0.0f;
    if (work->valueC == 0) {
        effect->stateA4++;
        effect->valueB4 = 128.0f;
        effect->valueD4 = -1;
    } else {
        effect->valueD4 = fn_8019D630() & 0x1E;
        effect->valueB4 = 255.0f;
        effect->stateA4 = 2;
    }
}
