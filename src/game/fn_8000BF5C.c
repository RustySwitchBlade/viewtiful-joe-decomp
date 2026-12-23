#include "game.h"
typedef f32 Mtx44[4][4];
typedef f32 Mtx[3][4];
void C_MTXOrtho(Mtx44, f32, f32, f32, f32, f32, f32);
void GXSetProjection(const Mtx44, s32);
void PSMTXIdentity(Mtx);
void GXLoadPosMtxImm(Mtx, u32);
void GXSetCurrentMtx(u32);
void GXSetCullMode(s32);
void GXSetZMode(s32, s32, s32);
void GXSetZCompLoc(s32);
void GXSetAlphaCompare(s32, u8, s32, s32, u8);
void GXSetNumTevStages(u8);
void GXSetNumChans(u8);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetChanCtrl(s32, s32, s32, s32, u32, s32, s32);
void GXSetBlendMode(s32, s32, s32, s32);

void fn_801A8B38(s32, s32);

void fn_8000BF5C(void) {
    Mtx44 projection;
    Mtx model;

    C_MTXOrtho(projection, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
    GXSetProjection(projection, 1);
    PSMTXIdentity(model);
    GXLoadPosMtxImm(model, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(2);
    GXSetZMode(1, 3, 1);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    fn_801A8B38(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetBlendMode(1, 4, 5, 0);
}
