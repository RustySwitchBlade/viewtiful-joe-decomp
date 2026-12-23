#include "game.h"

void PSVECSubtract(const GameVec3 *a, const GameVec3 *b, GameVec3 *out);
f32 PSVECDotProduct(const GameVec3 *a, const GameVec3 *b);

/*
 * With all heights taken as 0: returns 1 if c, d and e are all on the side of a that faces away from b (or level with
 * a), else 0. Also returns 0 if a and b coincide in the xz plane.
 */
f32 fn_800DF3D0(GameVec3 *a, GameVec3 *b, GameVec3 *c, GameVec3 *d, GameVec3 *e)
{
    GameVec3 flatA;
    GameVec3 flatB;
    GameVec3 flatC;
    GameVec3 flatD;
    GameVec3 flatE;
    GameVec3 direction;
    GameVec3 toC;
    GameVec3 toD;
    GameVec3 toE;
    f32 dotC;
    f32 dotD;
    f32 dotE;

    if (a->x == b->x && a->z == b->z) {
        return 0.0f;
    }
    flatA = *a;
    flatB = *b;
    flatC = *c;
    flatD = *d;
    flatE = *e;
    flatA.y = 0.0f;
    flatB.y = 0.0f;
    flatC.y = 0.0f;
    flatD.y = 0.0f;
    flatE.y = 0.0f;
    PSVECSubtract(&flatA, &flatB, &direction);
    PSVECSubtract(&flatA, &flatC, &toC);
    PSVECSubtract(&flatA, &flatD, &toD);
    PSVECSubtract(&flatA, &flatE, &toE);
    dotC = PSVECDotProduct(&toC, &direction);
    dotD = PSVECDotProduct(&toD, &direction);
    dotE = PSVECDotProduct(&toE, &direction);
    if (dotC <= 0.0f && dotD <= 0.0f && dotE <= 0.0f) {
        return 1.0f;
    }
    return 0.0f;
}
