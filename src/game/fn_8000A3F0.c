#include "game.h"

typedef struct Color {
    u8 r, g, b, a;
} Color;
typedef f32 Matrix[3][4];

void fn_801A7E04(void);
void GXSetProjection(void *, s32);
void GXSetChanMatColor(s32, Color);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXSetNumChans(s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetNumTexGens(s32);
void GXSetNumTevStages(s32);
void GXSetTevOrder(s32, s32, s32, s32);
void fn_801A8B38(s32, s32);
void GXSetCullMode(s32);
void fn_800F8B00(Matrix, void *, s32, s32, s32, s32);
void PSMTXConcat(Matrix, Matrix, Matrix);
void fn_800EA148(Matrix);
void GXLoadPosMtxImm(Matrix, s32);
void GXSetCurrentMtx(s32);

void fn_8000A3F0(void *position, s32 a, s32 b, s32 c, u32 color)
{
    Matrix mtx;
    union {
        u32 u;
        Color c;
    } tmp;

    fn_801A7E04();
    GXSetProjection((u8 *)lbl_803381B0 + 0x1A18, 0);
    if (color != 0) {
        tmp.u = color;
        GXSetChanMatColor(4, tmp.c);
        GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
        GXSetNumChans(1);
        if ((u8)color != 0xFF) {
            GXSetBlendMode(1, 4, 5, 0);
        }
    } else {
        GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
        GXSetNumChans(1);
    }
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    fn_801A8B38(0, 4);
    GXSetCullMode(2);
    fn_800F8B00(mtx, position, a, b, c, 1);
    PSMTXConcat((void *)((u8 *)lbl_803381B0 + 0x1A58), mtx, mtx);
    fn_800EA148(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
}
