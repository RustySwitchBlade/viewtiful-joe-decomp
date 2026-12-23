#include "game.h"

void GXSetTevColorIn(s32, s32, s32, s32, s32);
void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);

/*
 * Sets a TEV stage to one of five fixed combine modes. Stage 0 combines with the rasterized colour and
 * alpha, later stages with the previous stage's result.
 */
void fn_801A8B38(s32 stage, u32 mode)
{
    s32 colorIn;
    s32 alphaIn;

    if (stage == 0) {
        colorIn = 10;
        alphaIn = 5;
    } else {
        colorIn = 0;
        alphaIn = 0;
    }
    switch (mode) {
    case 1:
        GXSetTevColorIn(stage, colorIn, 8, 4, 15);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, 7, 7, alphaIn);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        break;
    case 0:
        GXSetTevColorIn(stage, 15, colorIn, 8, 15);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, alphaIn, 4, 7);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        break;
    case 3:
        GXSetTevColorIn(stage, 15, 15, 15, 8);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, 7, 7, 4);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        break;
    case 4:
        GXSetTevColorIn(stage, 15, 15, 15, colorIn);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, 7, 7, alphaIn);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        break;
    case 2:
        GXSetTevColorIn(stage, colorIn, 15, 8, 8);
        GXSetTevColorOp(stage, 0, 0, 0, 1, 0);
        GXSetTevAlphaIn(stage, 7, alphaIn, 4, 7);
        GXSetTevAlphaOp(stage, 0, 0, 0, 1, 0);
        break;
    }
}
