#include "game.h"

typedef struct Joint {
    u8 pad0[0xA0];
    GameVec3 position;  /* 0xA0 */
} Joint;

typedef struct EffectWork {
    u32 kind;
    f32 life;
} EffectWork;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;  /* 0x40 */
    u8 pad4C[0x50 - 0x4C];
    f32 value50;        /* 0x50 */
    u8 pad54[0x58 - 0x54];
    GameVec3 velocity;  /* 0x58 */
    u8 pad64[0x70 - 0x64];
    f32 gravity;        /* 0x70 */
    u8 pad74[0xA4 - 0x74];
    u8 state;           /* 0xA4 */
    u8 padA5[0xB4 - 0xA5];
    f32 alpha;          /* 0xB4 */
    u8 padB8[0xC4 - 0xB8];
    f32 alphaDamping;   /* 0xC4 */
    u8 padC8[0xD0 - 0xC8];
    u32 flags;          /* 0xD0 */
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;       /* 0x10C */
    u8 pad110[0x114 - 0x110];
    EffectWork work;    /* 0x114 */
    u8 pad11C[0x27C - 0x11C];
    GameVec3 value27C;  /* 0x27C */
    u8 pad288[0x364 - 0x288];
    f32 floorY;         /* 0x364 */
} Effect;

void PSVECScale(GameVec3 *, GameVec3 *, f32);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
Joint *fn_8019D610(u32, s32);
f32 fn_800E90A4(GameVec3 *, GameVec3 *);
void fn_800CA86C(Effect *);

/* Moves an effect for one frame, stops it at floorY and pulls x back to 0. Within 80 units of
   joint 1 of lbl_802C6280 it runs fn_800CA86C and goes to state 3; otherwise its life counts
   down and, below 120, becomes its alpha. The linked fn_800CA6F0 is the same without the motion. */
void fn_800CA478(Effect *effect)
{
    f32 dt = lbl_803381B0->value52484;
    EffectWork *work = &effect->work;
    Joint *target = fn_8019D610(lbl_802C6280.value84, 1);
    GameVec3 step;

    if (dt != 1.0f) {
        PSVECScale(&effect->velocity, &step, dt);
        PSVECAdd(&effect->position, &step, &effect->position);
    } else {
        PSVECAdd(&effect->position, &effect->velocity, &effect->position);
    }
    effect->velocity.y += effect->gravity * dt;
    if (effect->position.y < effect->floorY) {
        effect->position.y = effect->value50 = effect->floorY;
        effect->velocity.y = 0.0f;
    }
    if (effect->position.x < 0.0f) {
        effect->position.x += dt * 8.0f;
        if (effect->position.x > 0.0f) {
            effect->position.x = 0.0f;
        }
    }
    if (effect->position.x > 0.0f) {
        effect->position.x -= dt * 8.0f;
        if (effect->position.x < 0.0f) {
            effect->position.x = 0.0f;
        }
    }
    if (fn_800E90A4(&effect->value27C, &target->position) <= 6400.0f) {
        fn_800CA86C(effect);
        effect->flags &= ~0x20000;
        effect->flags &= ~0x2000;
        effect->flags10C = 0x01040100;
        effect->alpha = 255.0f;
        effect->alphaDamping = 0.96f;
        effect->state = 3;
        return;
    }
    work->life -= dt;
    if (work->life <= 0.0f) {
        effect->flags |= 1;
    }
    if (work->life < 120.0f) {
        effect->flags10C = 0x01040100;
        effect->flags &= ~0x2000;
        effect->alpha = work->life;
    }
}
