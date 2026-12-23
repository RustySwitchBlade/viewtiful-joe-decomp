#include "game.h"
#include "game_math.h"

f32 fn_80032EF8(f32 a);

/* out = a - b, with z wrapped */
void fn_80032FC0(const GameVec3* a, const GameVec3* b, GameVec3* out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = (f32)((s32)(a->z - b->z) % (s32)lbl_803381B0->period);
    out->z = fn_80032EF8(out->z);
}
