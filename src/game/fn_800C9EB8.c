#include "game.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;

typedef struct Effect {
    u8 pad0[0x40];
    Vec3 position;      /* 0x40 */
    u8 pad4C[0xC];
    Vec3 velocity;      /* 0x58 */
    Vec3 acceleration;  /* 0x64 */
    f32 gravity;        /* 0x70 */
    Vec3 rotation;      /* 0x74 */
    Vec3 spin;          /* 0x80 */
    u8 pad8C[0xC];
    f32 scale;          /* 0x98 */
    f32 scaleSpeed;     /* 0x9C */
    f32 scaleDamping;   /* 0xA0 */
    u8 padA4[4];
    f32 color[4];       /* 0xA8 */
    f32 colorDamping[4]; /* 0xB8 */
    u8 padC8[8];
    u32 flags;          /* 0xD0 */
    u8 padD4[3];
    u8 valueD7;         /* 0xD7 */
    u8 padD8[0x2C];
    f32 value104;       /* 0x104 */
    u8 pad108[0x145];
    u8 value24D;        /* 0x24D */
    u8 pad24E[2];
    f32 value250;       /* 0x250 */
    f32 value254;       /* 0x254 */
} Effect;

#define FRAME_TIME (*(f32 *)((u8 *)lbl_803381B0 + 0x52478))

void PSVECScale(Vec3 *, Vec3 *, f32);
void PSVECAdd(Vec3 *, Vec3 *, Vec3 *);
f64 __ieee754_pow(f64, f64);
s32 fn_800C4C4C(Effect *);
s32 fn_800C3358(Effect *, u32);

void fn_800C9EB8(Effect *effect)
{
    GameEntity *player = &lbl_802C6280;
    Vec3 step;
    s32 result;

    if (FRAME_TIME != 1.0f && !(effect->flags & 8)) {
        PSVECScale(&effect->velocity, &step, FRAME_TIME);
        PSVECAdd(&effect->position, &step, &effect->position);
        PSVECScale(&effect->acceleration, &step, FRAME_TIME);
        PSVECAdd(&effect->velocity, &step, &effect->velocity);
        effect->velocity.y += effect->gravity * FRAME_TIME;
        PSVECScale(&effect->spin, &step, FRAME_TIME);
        PSVECAdd(&effect->rotation, &step, &effect->rotation);
        effect->scale += effect->scaleSpeed * FRAME_TIME;
        effect->scaleSpeed *= __ieee754_pow(effect->scaleDamping, FRAME_TIME);
        effect->color[0] *= __ieee754_pow(effect->colorDamping[0], FRAME_TIME);
        effect->color[1] *= __ieee754_pow(effect->colorDamping[1], FRAME_TIME);
        effect->color[2] *= __ieee754_pow(effect->colorDamping[2], FRAME_TIME);
        effect->color[3] *= __ieee754_pow(effect->colorDamping[3], FRAME_TIME);
    } else {
        PSVECAdd(&effect->position, &effect->velocity, &effect->position);
        PSVECAdd(&effect->velocity, &effect->acceleration, &effect->velocity);
        effect->velocity.y += effect->gravity;
        PSVECAdd(&effect->rotation, &effect->spin, &effect->rotation);
        effect->scale += effect->scaleSpeed;
        effect->scaleSpeed *= effect->scaleDamping;
        effect->color[0] *= effect->colorDamping[0];
        effect->color[1] *= effect->colorDamping[1];
        effect->color[2] *= effect->colorDamping[2];
        effect->color[3] *= effect->colorDamping[3];
    }

    result = fn_800C4C4C(effect);
    if (result == 1) {
        effect->flags |= 1;
    }
    if (result == 2) {
        if (effect->flags & 0x8000) {
            effect->flags |= 1;
        }
        if (effect->value254 != 0.0f) {
            effect->value250 += FRAME_TIME;
            if (effect->value250 >= effect->value254) {
                effect->valueD7 = effect->value24D;
                effect->value250 = 0.0f;
                effect->value104 = 0.0f;
            }
        }
    }
    if (effect->color[3] < 1.0f
        || (effect->color[0] < 1.0f && effect->color[1] < 1.0f && effect->color[2] < 1.0f)) {
        effect->flags |= 1;
    }
    if (fn_800C3358(effect, 6)) {
        if (player->pad10E2[2] != 0) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                effect->flags |= 0x1000;
            } else {
                effect->flags &= ~0x1000;
            }
        } else {
            effect->flags |= 0x1000;
        }
    } else {
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            effect->flags |= 0x1000;
        } else {
            effect->flags &= ~0x1000;
        }
    }
}
