#include "game.h"
#include "game_math.h"

f32 fn_80032EF8(f32 a);
f32 PSVECDotProduct(const GameVec3* a, const GameVec3* b);
f32 acosf(f32 x);

/*
 * The original .rodata holds this initializer followed by an int-to-float double that nothing
 * references. Defining both here, ahead of the function's own pool, reproduces that layout.
 */
const GameVec3 lbl_801F8B00 __attribute__((section(".rodata"))) = {0.0f, 0.0f, 1.0f};
const f64 lbl_801F8B10 __attribute__((section(".rodata"))) = 4503601774854144.0;

/* Angle between the y/z direction from b to a (z wrapped) and +z, negative when a is below b */
f32 fn_8003307C(const GameVec3* a, const GameVec3* b) {
    GameVec3 delta;
    GameVec3 forward = lbl_801F8B00;
    f32 angle;

    delta.y = a->y - b->y;
    delta.x = 0.0f;
    delta.z = (f32)((s32)(a->z - b->z) % (s32)lbl_803381B0->period);
    delta.z = fn_80032EF8(delta.z);
    fn_800EA3D0(&delta, &delta);
    angle = acosf(PSVECDotProduct(&delta, &forward));
    if (delta.y < 0.0f) {
        angle = -angle;
    }
    return angle;
}
