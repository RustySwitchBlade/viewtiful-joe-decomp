#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct FadeEffect {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0xC];
    f32 colorA8;
    f32 colorAC;
    f32 colorB0;
} FadeEffect;

typedef struct FadeOwner {
    u8 pad0[0xAC];
    f32 angleAC;
    u8 padB0[0xF30];
    FadeEffect *effectFE0;
} FadeOwner;

f32 cosf(f32);

#define FADE_UP(x)                 \
    if ((x) < 255.0f) {            \
        (x) += 3.0f;               \
        if ((x) > 255.0f) {        \
            (x) = 255.0f;          \
        }                          \
    }

#define FADE_DOWN(x)               \
    if ((x) > 60.0f) {             \
        (x) -= 3.0f;               \
        if ((x) < 60.0f) {         \
            (x) = 60.0f;           \
        }                          \
    }

/* Fades the owner's effect colour: 0 raises all three channels to 255; 1, 2 and 3 lower
   the other two to 60, leaving red, green or blue. pulse swings value98 around 0.5. */
void fn_800AA2FC(FadeOwner *owner, s32 channel, s32 pulse)
{
    FadeEffect *effect = owner->effectFE0;
    f32 step = lbl_803381B0->value52484;

    if (channel == 0) {
        FADE_UP(effect->colorA8);
        FADE_UP(effect->colorAC);
        FADE_UP(effect->colorB0);
    } else if (channel == 1) {
        FADE_DOWN(effect->colorAC);
        FADE_DOWN(effect->colorB0);
    } else if (channel == 2) {
        FADE_DOWN(effect->colorA8);
        FADE_DOWN(effect->colorB0);
    } else if (channel == 3) {
        FADE_DOWN(effect->colorA8);
        FADE_DOWN(effect->colorAC);
    }
    if (pulse) {
        owner->angleAC += step * 0.6f;
        while (owner->angleAC >= 3.1415927f) {
            owner->angleAC -= 6.2831855f;
        }
        while (owner->angleAC <= -3.1415927f) {
            owner->angleAC += 6.2831855f;
        }
        effect->value98 = cosf(owner->angleAC) * 0.15f * step + 0.5f;
    }
}
