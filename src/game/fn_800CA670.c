#include "game.h"

typedef struct Effect {
    u8 pad0[0x44];
    f32 y;              /* 0x44 */
    u8 pad48[0xB4 - 0x48];
    f32 alpha;          /* 0xB4 */
    u8 padB8[0xC4 - 0xB8];
    f32 alphaDamping;   /* 0xC4 */
} Effect;

f64 __ieee754_pow(f64, f64);

/* Raises an effect by 3 units per frame and fades it by its damping factor. */
void fn_800CA670(Effect *effect)
{
    f32 dt = lbl_803381B0->value52484;

    effect->y += dt * 3.0f;
    if (dt != 1.0f) {
        effect->alpha *= __ieee754_pow(effect->alphaDamping, dt);
    } else {
        effect->alpha *= effect->alphaDamping;
    }
}
