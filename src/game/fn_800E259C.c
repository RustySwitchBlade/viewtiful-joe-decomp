#include "game.h"
#include "game_video.h"

typedef struct Color { u8 r, g, b, a; } Color;

typedef struct ColorFade {
    u8 from[4];
    u8 to[4];
    Color now;
    u8 padC[0x14 - 0xC];
    f32 z;
    u16 flags;
    u8 pad1A[2];
    u32 frames;
    u32 frame;
} ColorFade;

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a scalar would be addressed as small data. */
typedef union { u8 u8v; f32 f32v; } Pipe;
extern volatile Pipe GXWGFifo[];
static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    GXWGFifo[0].f32v = x;
    GXWGFifo[0].f32v = y;
    GXWGFifo[0].f32v = z;
}
static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo[0].u8v = r;
    GXWGFifo[0].u8v = g;
    GXWGFifo[0].u8v = b;
    GXWGFifo[0].u8v = a;
}

void GXSetViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXSetScissor(u32 x, u32 y, u32 width, u32 height);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetColorUpdate(u8);
void C_MTXOrtho(f32 (*m)[4], f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void GXSetProjection(f32 (*proj)[4], s32 type);
void PSMTXIdentity(f32 (*mtx)[4]);
void GXLoadPosMtxImm(f32 (*mtx)[4], u32 id);
void GXSetCurrentMtx(u32 id);
void GXSetCullMode(s32);
void GXSetZMode(u8, s32, u8);
void GXSetZCompLoc(u8);
void GXSetAlphaCompare(s32, u8, s32, s32, u8);
void GXSetNumTexGens(u8);
void GXSetNumTevStages(u8);
void fn_801A8B38(s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetNumChans(u8);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXBegin(s32, s32, s32);

/* Draws a quad over the whole frame buffer in the fade's current colour, blended by its alpha. */
void fn_800E259C(ColorFade *fade)
{
    f32 projection[4][4];
    f32 matrix[3][4];
    GameRenderMode *mode = &lbl_80223360;

    GXSetViewport(lbl_803381B0->viewportX, lbl_803381B0->viewportY, lbl_803381B0->viewportWidth, lbl_803381B0->viewportHeight, 0.0f, 1.0f);
    GXSetScissor(lbl_803381B0->viewportX, lbl_803381B0->viewportY, lbl_803381B0->viewportWidth, lbl_803381B0->viewportHeight);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetColorUpdate(1);
    C_MTXOrtho(projection, 0.0f, mode->xfbHeight, 0.0f, (u16)mode->fbWidth, 0.0f, -10000.0f);
    GXSetProjection(projection, 1);
    PSMTXIdentity(matrix);
    GXLoadPosMtxImm(matrix, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    GXSetZMode(1, 3, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    fn_801A8B38(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 1, 1, 0, 2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXBegin(0x80, 0, 4);
    GXPosition3f32(0.0f, 0.0f, fade->z);
    GXColor4u8(fade->now.r, fade->now.g, fade->now.b, fade->now.a);
    GXPosition3f32((u16)mode->fbWidth, 0.0f, fade->z);
    GXColor4u8(fade->now.r, fade->now.g, fade->now.b, fade->now.a);
    GXPosition3f32((u16)mode->fbWidth, mode->xfbHeight, fade->z);
    GXColor4u8(fade->now.r, fade->now.g, fade->now.b, fade->now.a);
    GXPosition3f32(0.0f, mode->xfbHeight, fade->z);
    GXColor4u8(fade->now.r, fade->now.g, fade->now.b, fade->now.a);
}
