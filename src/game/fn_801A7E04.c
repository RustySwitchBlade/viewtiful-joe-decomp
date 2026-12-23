#include "game.h"

void GXSetAlphaCompare(s32, s32, s32, s32, s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetCullMode(s32);
void GXSetProjection(u8 *, s32);
void GXSetZCompLoc(s32);
void GXSetZMode(s32, s32, s32);

void fn_801A7E04(void) {
    GXSetProjection(&lbl_803381B0->pad19F4[0x24], 0);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
    GXSetCullMode(0);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetBlendMode(0, 1, 0, 0);
}
