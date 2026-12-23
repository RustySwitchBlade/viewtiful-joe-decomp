#include "game.h"

typedef f32 Mtx[3][4];
typedef f32 Mtx44[4][4];

typedef struct Color {
    u8 r, g, b, a;
} Color;

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a 2-byte scalar would be addressed as small data. */
typedef union {
    s16 s16v;
} Pipe;
extern volatile Pipe GXWGFifo[];

static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    GXWGFifo[0].s16v = x;
    GXWGFifo[0].s16v = y;
    GXWGFifo[0].s16v = z;
}

void fn_801A7E04(void);
void GXSetViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXSetScissor(u32 x, u32 y, u32 width, u32 height);
void C_MTXOrtho(Mtx44, f32, f32, f32, f32, f32, f32);
void GXSetProjection(Mtx44, s32);
void GXSetChanMatColor(s32, Color);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXSetNumChans(s32);
void GXSetBlendMode(s32, s32, s32, s32);
void PSMTXIdentity(Mtx);
void fn_800EA148(Mtx);
void GXLoadPosMtxImm(Mtx, s32);
void GXSetCurrentMtx(s32);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void fn_801A8B38(s32, s32);
void GXSetNumTexGens(s32);
void GXSetNumTevStages(s32);
void GXSetNumIndStages(s32);
void GXSetZMode(s32, s32, s32);
void GXSetColorUpdate(s32);
void GXSetAlphaUpdate(s32);
void GXBegin(s32, s32, s32);

/* Sets up GX to draw untextured 2D shapes in 512 x 448 screen coordinates: in `color`, blended if its alpha is not 0xFF,
   or in the vertices' own colors if `color` is 0. */
void fn_8000A54C(u32 color)
{
    Mtx mtx;
    Mtx44 projection;
    union {
        u32 u;
        Color c;
    } tmp;

    fn_801A7E04();
    GXSetViewport(lbl_803381B0->viewportX, lbl_803381B0->viewportY, lbl_803381B0->viewportWidth,
                  lbl_803381B0->viewportHeight, 0.0f, 1.0f);
    GXSetScissor(lbl_803381B0->viewportX, lbl_803381B0->viewportY, lbl_803381B0->viewportWidth,
                 lbl_803381B0->viewportHeight);
    C_MTXOrtho(projection, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
    GXSetProjection(projection, 1);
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
    PSMTXIdentity(mtx);
    fn_800EA148(mtx);
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    fn_801A8B38(0, 4);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
}

/* Draws a quad over (0, 0)-(512, 448) at z 100, the far plane, in `color`, writing the Z buffer. */
void fn_8000A76C(u32 color)
{
    fn_8000A54C(color);
    GXSetZMode(1, 7, 1);
    GXBegin(0x98, 0, 4);
    GXPosition3s16(0, 0, 100);
    GXPosition3s16(512, 0, 100);
    GXPosition3s16(0, 448, 100);
    GXPosition3s16(512, 448, 100);
}

/* Draws the same quad into the Z buffer only. */
void fn_8000A7F0(void)
{
    fn_8000A54C(0xFFFFFFFF);
    GXSetZMode(1, 7, 1);
    GXSetColorUpdate(0);
    GXSetAlphaUpdate(0);
    GXBegin(0x98, 0, 4);
    GXPosition3s16(0, 0, 100);
    GXPosition3s16(512, 0, 100);
    GXPosition3s16(0, 448, 100);
    GXPosition3s16(512, 448, 100);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
}
