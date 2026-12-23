#include "game.h"

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    u8 pad64[0x70 - 0x64];
    f32 value70;
    u8 pad74[0xA4 - 0x74];
    u8 stateA4;
    u8 padA5[0xD0 - 0xA5];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    u8 work114[0x27C - 0x114];
    GameVec3 vector27C;
} Effect;

/* The part of the effect from 0x114 on. */
typedef struct EffectWork {
    u8 pad0[0x10];
    f32 angle10;
    u8 pad14[0x18 - 0x14];
    u16 timer18;
} EffectWork;

typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x19C - 0x6C];
    GameVec3 vector19C;
    u8 pad1A8[0x1112 - 0x1A8];
    s16 value1112;
} Player;

typedef struct GameView {
    u8 pad0[0xE0];
    s16 gauge;
    s16 gaugeLength;
    u8 padE4[0xF8 - 0xE4];
    u32 valueF8;
} GameView;

#define G ((GameView *)lbl_803381B0)

f32 cosf(f32);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
s32 fn_80129D10(s32, s32);
void fn_800D75D4(s32);
s32 fn_800C3358(void *, s32);
s32 fn_800C4C4C(void *);

/* Draws an effect to the player for at most 120 or 20 frames. At the end, or once it is near enough,
   adds 1, 10, 50 or 100 to Game+0xF8 by its id, limits the gauge at Game+0xE0 and flags the effect. */
void fn_800C8834(Effect *effect)
{
    EffectWork *work = (EffectWork *)effect->work114;
    Player *player = (Player *)&lbl_802C6280;
    u16 frames;
    f32 distance;

    effect->position.y += cosf(work->angle10) * 20.0f;
    if (effect->stateA4 == 4) {
        work->angle10 += 0.0016666667f;
        frames = 120;
    } else {
        work->angle10 += 0.2f;
        frames = 20;
    }
    effect->position.x += (player->position.x - effect->position.x) / frames * work->timer18;
    effect->position.y += (player->position.y - effect->position.y + 30.0f) / frames * work->timer18;
    effect->position.z += (player->position.z - effect->position.z) / frames * work->timer18;
    distance = fn_800E90A4(&effect->vector27C, &player->vector19C);
    if (++work->timer18 >= frames || distance < 6400.0f) {
        fn_80129D10(0, 0x57);
        fn_800D75D4(2);
        if (fn_800C3358(effect, 0xDD)) {
            G->valueF8 ++;
        }
        if (fn_800C3358(effect, 0xDE)) {
            G->valueF8 += 10;
        }
        if (fn_800C3358(effect, 0xDF)) {
            G->valueF8 += 50;
        }
        if (fn_800C3358(effect, 0xE0)) {
            G->valueF8 += 100;
        }
        if (G->gauge > G->gaugeLength) {
            G->gauge = G->gaugeLength;
        }
        player->value1112 = 300;
        effect->flagsD0 |= 1;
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
