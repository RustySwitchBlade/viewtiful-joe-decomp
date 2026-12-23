#include "game.h"
extern void fn_800DF13C(GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *);
extern void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);
extern f32 PSVECDotProduct(GameVec3 *, GameVec3 *);
f32 fn_800DF310(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d) {
    register GameVec3 *areg __asm__("r28") = a;
    register GameVec3 *breg __asm__("r30") = b;
    GameVec3 delta;
    GameVec3 normal;
    fn_800DF13C(breg, c, d, &normal);
    PSVECSubtract(areg, breg, &delta);
    return PSVECDotProduct(&delta, &normal);
}
