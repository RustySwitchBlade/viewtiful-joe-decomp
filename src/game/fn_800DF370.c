#include "game.h"
extern void fn_800DF13C(GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *);
extern void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);
extern f32 PSVECDotProduct(GameVec3 *, GameVec3 *);
f32 fn_800DF370(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, GameVec3 *e) {
    GameVec3 delta, normal;
    fn_800DF13C(c, d, e, &normal);
    PSVECSubtract(b, a, &delta);
    return PSVECDotProduct(&delta, &normal);
}
