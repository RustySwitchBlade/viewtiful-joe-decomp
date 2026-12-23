#include "game.h"

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    u8 pad64[0x70 - 0x64];
    f32 value70;
    GameVec3 rotation;
    u8 pad80[0xA4 - 0x80];
    u8 stateA4;
    u8 countA5;
    u8 padA6[0xA8 - 0xA6];
    f32 colorA8[4];
    f32 scaleB8[4];
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x114 - 0x110];
    u8 work114[0x27C - 0x114];
    GameVec3 vector27C;
    u8 pad288[0x364 - 0x288];
    f32 value364;
} Effect;

/* The part of the effect from 0x114 on. */
typedef struct EffectWork {
    GameVec3 vector0;
    u8 padC[0x10 - 0xC];
    f32 angle10;
    u8 pad14[0x18 - 0x14];
    u16 timer18;
    u16 value1A;
} EffectWork;

typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x19C - 0x6C];
    GameVec3 vector19C;
} Player;

void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
s32 fn_800C4C4C(void *);
void fn_800C49D4(void *);
void fn_800DD838(void *);
void fn_8019CAC0(void *);
void fn_8019D768(GameVec3, GameVec3 *);

extern void (*lbl_802210AC[])(Effect *);

/* Passes the effect to fn_8019CAC0 when flag 1 is set; else calls the handler of its state and does the
   same once colorA8[3] is below 80. */
void fn_800C821C(Effect *effect)
{
    s32 done = 0;

    if (effect->flagsD0 & 1) {
        fn_8019CAC0(effect);
        return;
    }
    lbl_802210AC[effect->stateA4](effect);
    if (effect->colorA8[3] < 80.0f) {
        done = 1;
    }
    if (done) {
        fn_8019CAC0(effect);
    }
}

/* Sets the first state of an effect: 4, with the colour and scale reset, when the upper half of
   Game+0xC8C is 0x0200, else 1. */
void fn_800C82A4(Effect *effect)
{
    EffectWork *work = (EffectWork *)effect->work114;
    u8 state;

    fn_800C49D4(effect);
    work->value1A = 2;
    effect->flagsD0 |= 0x20000;
    fn_800DD838(effect);
    if ((*(u32 *)((u8 *)lbl_803381B0 + 0xC8C) & 0xFFFF0000) == 0x02000000) {
        effect->flagsD0 &= ~0x1000;
        effect->colorA8[0] = 255.0f;
        effect->colorA8[1] = 255.0f;
        effect->colorA8[2] = 255.0f;
        effect->colorA8[3] = 255.0f;
        effect->scaleB8[0] = 1.0f;
        effect->scaleB8[1] = 1.0f;
        effect->scaleB8[2] = 1.0f;
        effect->scaleB8[3] = 1.0f;
        work->timer18 = 0;
        state = 4;
    } else {
        state = 1;
    }
    effect->stateA4 = state;
}

/* Moves an effect by its rotated vector58. Below value364 the vector restarts from the work vector, which
   loses a quarter each time; the 17th time the state advances. After more than four times the effect goes
   to state 2 when it is close to the player; else its timer runs down to the end flag, and the last 120
   frames are copied to colorA8[3]. */
void fn_800C835C(Effect *effect)
{
    GameVec3 delta;
    GameMatrix matrix;
    EffectWork *work = (EffectWork *)effect->work114;
    Player *player = (Player *)&lbl_802C6280;

    fn_800F89C4(matrix, effect->rotation);
    PSMTXMultVec(matrix, &effect->vector58, &delta);
    PSVECAdd(&effect->position, &delta, &effect->position);
    effect->vector58.y -= effect->value70;
    if (effect->position.y < effect->value364) {
        work->vector0.x -= work->vector0.x * 0.25f;
        work->vector0.y -= work->vector0.y * 0.25f;
        work->vector0.z -= work->vector0.z * 0.25f;
        effect->vector58.x = work->vector0.x;
        effect->vector58.y = work->vector0.y;
        effect->vector58.z = work->vector0.z;
        work->timer18 = 360;
        work->angle10 = 0.0f;
        if (++effect->countA5 > 16) {
            effect->countA5 = 0;
            effect->stateA4++;
            effect->flagsD0 &= ~0x20000;
        }
    }
    if (effect->countA5 > 4) {
        if (fn_800E90A4(&effect->vector27C, &player->vector19C) < 22500.0f) {
            effect->stateA4 = 2;
            effect->countA5 = 0;
            effect->flagsD0 &= ~0x1000;
            effect->colorA8[0] = 255.0f;
            effect->colorA8[1] = 255.0f;
            effect->colorA8[2] = 255.0f;
            effect->colorA8[3] = 255.0f;
            effect->scaleB8[0] = 1.0f;
            effect->scaleB8[1] = 1.0f;
            effect->scaleB8[2] = 1.0f;
            effect->scaleB8[3] = 1.0f;
            work->timer18 = 0;
        } else {
            if (--work->timer18 == 0) {
                effect->flagsD0 |= 1;
            }
            if (work->timer18 < 120) {
                effect->value10C = 0x01040100;
                effect->colorA8[3] = work->timer18;
            }
        }
    }
    if (effect->position.x < 0.0f) {
        effect->position.x += 8.0f;
        if (effect->position.x > 0.0f) {
            effect->position.x = 0.0f;
        }
    }
    if (effect->position.x > 0.0f) {
        effect->position.x -= 8.0f;
        if (effect->position.x < 0.0f) {
            effect->position.x = 0.0f;
        }
    }
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}

/* Adds 2 to the state when the effect's z is more than 800 from the player's or fn_8019D768's result for
   vector27C is out of range, or 1 when vector27C is within 150 of the player's vector19C; both reset the
   colour, its scale and the timer. Else the timer runs down to the end flag, and its last 120 frames are
   copied to colorA8[3]. */
void fn_800C85FC(Effect *effect)
{
    GameVec3 screen;
    EffectWork *work = (EffectWork *)effect->work114;
    Player *player = (Player *)&lbl_802C6280;

    fn_8019D768(effect->vector27C, &screen);
    if (effect->position.z > player->position.z + 800.0f || effect->position.z < player->position.z - 800.0f
        || screen.x > 632.0f || screen.x < -120.0f || screen.y > 568.0f || screen.y < -120.0f) {
        effect->stateA4++;
        goto next;
    }
    if (fn_800E90A4(&effect->vector27C, &player->vector19C) < 22500.0f) {
    next:
        effect->flagsD0 &= ~0x1000;
        effect->colorA8[0] = 255.0f;
        effect->colorA8[1] = 255.0f;
        effect->colorA8[2] = 255.0f;
        effect->colorA8[3] = 255.0f;
        effect->scaleB8[0] = 1.0f;
        effect->scaleB8[1] = 1.0f;
        effect->scaleB8[2] = 1.0f;
        effect->scaleB8[3] = 1.0f;
        effect->stateA4++;
        work->timer18 = 0;
    } else {
        if (--work->timer18 == 0) {
            effect->flagsD0 |= 1;
        }
        if (work->timer18 < 120) {
            effect->value10C = 0x01040100;
            effect->colorA8[3] = work->timer18;
        }
    }
    effect->vector58.y -= effect->value70;
    if (effect->position.x < 0.0f) {
        effect->position.x += 8.0f;
        if (effect->position.x > 0.0f) {
            effect->position.x = 0.0f;
        }
    }
    if (effect->position.x > 0.0f) {
        effect->position.x -= 8.0f;
        if (effect->position.x < 0.0f) {
            effect->position.x = 0.0f;
        }
    }
    if (fn_800C4C4C(effect) == 1) {
        effect->flagsD0 |= 1;
    }
}
