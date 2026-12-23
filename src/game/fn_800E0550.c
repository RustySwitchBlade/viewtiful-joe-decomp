#include "game.h"
#include "game_math.h"
extern void PSVECNormalize(const GameVec3 *, GameVec3 *);
extern void PSVECCrossProduct(const GameVec3 *, const GameVec3 *, GameVec3 *);
extern void PSMTXIdentity(void *);
void fn_800E0550(const GameVec3 *a, const GameVec3 *b, GameMatrix matrix) {
    GameVec3 basis0, basis1, basis2;
    PSVECNormalize(b, &basis0);
    PSVECNormalize(a, &basis2);
    PSVECCrossProduct(&basis2, &basis0, &basis1);
    PSVECNormalize(&basis1, &basis1);
    PSVECCrossProduct(&basis1, &basis2, &basis0);
    PSVECNormalize(&basis0, &basis0);
    PSMTXIdentity(matrix);
    ((f32 *)matrix)[0] = basis0.x; ((f32 *)matrix)[4] = basis0.y; ((f32 *)matrix)[8] = basis0.z;
    ((f32 *)matrix)[1] = basis1.x; ((f32 *)matrix)[5] = basis1.y; ((f32 *)matrix)[9] = basis1.z;
    ((f32 *)matrix)[2] = basis2.x; ((f32 *)matrix)[6] = basis2.y; ((f32 *)matrix)[10] = basis2.z;
}
