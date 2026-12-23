#include "game.h"

typedef struct Effect {
    u8 pad0[0x74];
    GameVec3 rotation;  /* 0x74 */
    GameVec3 spin;      /* 0x80 */
    u8 pad8C[0x98 - 0x8C];
    f32 scale;          /* 0x98 */
    f32 scaleSpeed;     /* 0x9C */
    u8 padA0[0xB4 - 0xA0];
    f32 alpha;          /* 0xB4 */
    u8 padB8[0xC4 - 0xB8];
    f32 alphaDamping;   /* 0xC4 */
} Effect;

void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
s32 fn_800C4C4C(Effect *);

/* Rotates an effect, grows it up to scale 2 and fades it by its damping factor. */
void fn_800CB530(Effect *effect)
{
    PSVECAdd(&effect->rotation, &effect->spin, &effect->rotation);
    effect->scale += effect->scaleSpeed;
    if (effect->scale >= 2.0f) {
        effect->scale = 2.0f;
    }
    effect->alpha *= effect->alphaDamping;
    fn_800C4C4C(effect);
}
