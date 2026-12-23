#include "game.h"

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x70 - 0x4C];
    f32 value70;
    u8 pad74[0x98 - 0x74];
    f32 value98;
    f32 value9C;
    u8 padA0[0xA4 - 0xA0];
    u8 stateA4;
    u8 padA5[0xA8 - 0xA5];
    f32 colorA8[4];
    f32 scaleB8[4];
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x114 - 0x110];
    u8 work114[0x20];
} Effect;

/* The part of the effect from 0x114 on. */
typedef struct EffectWork {
    GameVec3 vector0;
    u8 padC[0x10 - 0xC];
    u16 timer10;
    u16 delay12;
    u16 value14;
    u16 value16;
    f32 limit18;
    s16 step1C;
} EffectWork;

typedef struct Player {
    u8 pad0[0x10C4];
    GameVec3 vector10C4;
} Player;

void fn_800C49D4(void *);
void fn_8019CAC0(void *);

extern void (*lbl_802210A0[])(Effect *);

/* Passes the effect to fn_8019CAC0 when flag 1 is set; else calls the handler of its state and does the
   same once colorA8[3] or all three other colours are below 1. */
void fn_800C7FA8(Effect *effect)
{
    s32 done = 0;

    if (effect->flagsD0 & 1) {
        fn_8019CAC0(effect);
        return;
    }
    lbl_802210A0[effect->stateA4](effect);
    if (effect->colorA8[3] < 1.0f
        || (effect->colorA8[0] < 1.0f && effect->colorA8[1] < 1.0f && effect->colorA8[2] < 1.0f)) {
        done = 1;
    }
    if (done) {
        fn_8019CAC0(effect);
    }
}

/* Places an effect at its work vector from Player+0x10C4, 20 lower, and sets state 1. */
void fn_800C8054(Effect *effect)
{
    EffectWork *work = (EffectWork *)effect->work114;
    Player *player = (Player *)&lbl_802C6280;

    fn_800C49D4(effect);
    effect->position.x = player->vector10C4.x + work->vector0.x;
    effect->position.y = player->vector10C4.y + work->vector0.y - 20.0f;
    effect->stateA4 = 1;
}

/* Places an effect as fn_800C8054 does. Once delay12 has run out it grows value98 by value9C, scales
   colorA8[3] and, while timer10 lasts, moves the work vector by step1C with value98 limited to limit18.
   Before that, value14 makes the effect shake by 4 up and down. */
void fn_800C80C0(Effect *effect)
{
    EffectWork *work = (EffectWork *)effect->work114;
    Player *player = (Player *)&lbl_802C6280;

    effect->position.x = player->vector10C4.x + work->vector0.x;
    effect->position.y = player->vector10C4.y + work->vector0.y - 20.0f;
    if (work->delay12 == 0) {
        effect->value98 += effect->value9C;
        if (work->value14 != 0) {
            if (work->value16 != 0) {
                effect->position.y += effect->value70;
            }
            effect->value10C = 0x01040100;
        }
        effect->colorA8[3] *= effect->scaleB8[3];
        if (work->timer10 != 0) {
            work->vector0.x += work->step1C;
            work->timer10 -= abs(work->step1C);
            if (work->limit18 < effect->value98) {
                effect->value98 = work->limit18;
            }
        }
    } else {
        work->delay12--;
    }
    if (work->delay12 != 0 && work->value14 != 0) {
        if (work->delay12 & 1) {
            effect->position.y -= 4.0f;
        } else {
            effect->position.y += 4.0f;
        }
    }
}
