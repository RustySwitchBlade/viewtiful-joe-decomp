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
    u8 padD4[0x38];
    u32 flags10C;       /* 0x10C */
} Effect;

void PSVECScale(Vec3 *, Vec3 *, f32);
void PSVECAdd(Vec3 *, Vec3 *, Vec3 *);
f64 __ieee754_pow(f64, f64);
s32 fn_800C4C4C(Effect *);

/* Advances the effect's motion, scale and colour by one step, scaled by value52478 unless that is 1 or flag 8 is set.
   Sets flag 1 when fn_800C4C4C returns 1. */
void fn_800C609C(Effect *effect)
{
    Vec3 step;

    if (lbl_803381B0->value52478 != 1.0f && !(effect->flags & 8)) {
        PSVECScale(&effect->velocity, &step, lbl_803381B0->value52478);
        PSVECAdd(&effect->position, &step, &effect->position);
        PSVECScale(&effect->acceleration, &step, lbl_803381B0->value52478);
        PSVECAdd(&effect->velocity, &step, &effect->velocity);
        effect->velocity.y += effect->gravity * lbl_803381B0->value52478;
        PSVECScale(&effect->spin, &step, lbl_803381B0->value52478);
        PSVECAdd(&effect->rotation, &step, &effect->rotation);
        effect->scale += effect->scaleSpeed * lbl_803381B0->value52478;
        effect->scaleSpeed *= __ieee754_pow(effect->scaleDamping, lbl_803381B0->value52478);
        effect->color[0] *= __ieee754_pow(effect->colorDamping[0], lbl_803381B0->value52478);
        effect->color[1] *= __ieee754_pow(effect->colorDamping[1], lbl_803381B0->value52478);
        effect->color[2] *= __ieee754_pow(effect->colorDamping[2], lbl_803381B0->value52478);
        effect->color[3] *= __ieee754_pow(effect->colorDamping[3], lbl_803381B0->value52478);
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

    if (effect->color[3] < 128.0f) {
        effect->flags10C = 0x1040100;
    }
    if (fn_800C4C4C(effect) == 1) {
        effect->flags |= 1;
    }
}
