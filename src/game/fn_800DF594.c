#include "game.h"
#include "game_math.h"
extern f32 fn_800DEFE4(GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
extern void PSVECSubtract(const GameVec3 *, const GameVec3 *, GameVec3 *);
extern f32 PSVECDotProduct(const GameVec3 *, const GameVec3 *);
void fn_800DF594(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d) {
    GameVec3 projected, delta1, delta2;
    fn_800DEFE4(a, c, d, &projected, 1);
    PSVECSubtract(b, a, &delta1);
    PSVECSubtract(a, &projected, &delta2);
    PSVECDotProduct(&delta1, &delta2);
}
