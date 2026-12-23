#include "game.h"
#include "game_math.h"

f32 fn_80032EF8(f32 a);
void PSVECSubtract(const GameVec3* a, const GameVec3* b, GameVec3* ab);
f32 PSVECMag(const GameVec3* v);

/* Distance from a to b, with z wrapped */
f32 fn_8003320C(const GameVec3* a, const GameVec3* b) {
    GameVec3 delta;

    PSVECSubtract(b, a, &delta);
    delta.z = (f32)((s32)(b->z - a->z) % (s32)lbl_803381B0->period);
    delta.z = fn_80032EF8(delta.z);
    return PSVECMag(&delta);
}
