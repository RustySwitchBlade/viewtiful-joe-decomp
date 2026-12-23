#include "game.h"

void PSVECAdd(s32, GameVec3 *, s32);
void PSVECScale(GameVec3 *, GameVec3 *, f32);
void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);

void fn_801A4904(s32 arg0, s32 arg1, f32 farg0) {
    GameVec3 sp8;

    PSVECSubtract(&lbl_803381B0->position1AB8, &lbl_803381B0->position19E8, &sp8);
    fn_800EA3D0(&sp8, &sp8);
    PSVECScale(&sp8, &sp8, farg0);
    PSVECAdd(arg0, &sp8, arg1);
}
