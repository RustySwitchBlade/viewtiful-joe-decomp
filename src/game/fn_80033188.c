#include "game.h"
#include "game_math.h"

f32 fn_80032EF8(f32 a);

/* z distance from a to b on the wrapping z axis */
f32 fn_80033188(const GameVec3* a, const GameVec3* b) {
    return fn_80032EF8((f32)((s32)(b->z - a->z) % (s32)lbl_803381B0->period));
}
