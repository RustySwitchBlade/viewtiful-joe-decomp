#include "game.h"
#include "game_math.h"
extern void PSVECSubtract(const GameVec3 *, const GameVec3 *, GameVec3 *);
extern void fn_800EA4BC(GameVec3 *, GameVec3 *, GameVec3 *);
extern void fn_800EA3D0(GameVec3 *, GameVec3 *);
void fn_800DF13C(GameVec3 *origin, GameVec3 *a, GameVec3 *b, GameVec3 *out) {
    GameVec3 va, vb;
    PSVECSubtract(a, origin, &va);
    PSVECSubtract(b, origin, &vb);
    fn_800EA4BC(&vb, &va, out);
    fn_800EA3D0(out, out);
}
