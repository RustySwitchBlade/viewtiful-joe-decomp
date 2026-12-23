#include "game.h"
#include "os_fastcast.h"

typedef f32 Mtx[3][4];
typedef struct Vec { f32 x, y, z; } Vec;
typedef struct TexObj { u32 words[8]; } TexObj;
typedef struct Color { u8 r, g, b, a; } Color;
typedef union ColorWord { u32 word; Color c; } ColorWord;

/* Partial: the object lbl_80338248 points at. */
typedef struct State {
    u32 flags;
    Vec view; /* 0x4 */
    u8 pad10[0x2C - 0x10];
    TexObj textures[3]; /* 0x2C */
    TexObj *texture8C;
    u8 pad90[0x94 - 0x90];
    Mtx matrix94;
    u8 *imageC4; /* the indirect texture: sizeCC by sizeCC cells of two bytes, in 4x4 tiles */
    ColorWord colorC8;
    u8 sizeCC;
    u8 padCD[0xCF - 0xCD];
    s8 noTexCoordsCF;
    u8 padD0[0x10A - 0xD0];
    s16 value10A;
    u8 pad10C[0x1A0 - 0x10C];
    u8 image1A0[0x2000];
    u8 image21A0[0xA000];
    f32 heights[2][0x1000]; /* 0xC1A0 */
    u8 pad141A0[0x181A0 - 0x141A0];
    f32 *current; /* 0x181A0: the one of the two height fields written last */
} State;

/* The screen-effect flag words, one bit per effect, the top bit for effect 0: as the game sets them, as fn_801A8EF0
   latched them for this frame, and as they were latched before that. fn_801A910C calls lbl_8024AB1C[i](i) for each
   effect i whose bit is set in the second word. */
typedef struct EffectFlags { u8 pad[0xA98]; u32 requested[1]; u32 current[1]; u32 previous[1]; } EffectFlags;
#define EFFECTS ((EffectFlags *)lbl_803381B0)
#define NEWLY_SET(effect)                                                                                     \
    ((EFFECTS->current[(effect) >> 5] ^ EFFECTS->previous[(effect) >> 5]) & EFFECTS->current[(effect) >> 5] & \
     (0x80000000U >> ((effect) & 31)))

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a scalar would be addressed as small data. */
typedef union { s16 s16v; u32 u32v; f32 f32v; } Pipe;
extern volatile Pipe GXWGFifo[];
static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    GXWGFifo[0].s16v = x;
    GXWGFifo[0].s16v = y;
    GXWGFifo[0].s16v = z;
}
static inline void GXTexCoord2s16(s16 s, s16 t) {
    GXWGFifo[0].s16v = s;
    GXWGFifo[0].s16v = t;
}

extern State *lbl_80338248;

void fn_801A7E04(void);
void GXSetViewport(f32 x, f32 y, f32 width, f32 height, f32 nearZ, f32 farZ);
void GXSetScissor(u32 x, u32 y, u32 width, u32 height);
void C_MTXOrtho(f32 (*m)[4], f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void GXSetProjection(f32 (*proj)[4], s32 type);
void GXLoadPosMtxImm(f32 (*mtx)[4], u32 id);
void GXSetCurrentMtx(u32 id);
void GXSetZMode(s32, s32, s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXSetChanMatColor(s32, Color);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32, s32);
void GXSetNumChans(u8);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void GXSetTevColorIn(s32, s32, s32, s32, s32);
void GXSetTevColorOp(s32, s32, s32, s32, s32, s32);
void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
void GXSetTevAlphaOp(s32, s32, s32, s32, s32, s32);
void DCFlushRange(void *, u32);
void GXInitTexObj(TexObj *, void *, u16, u16, s32, s32, s32, u8);
void GXSetIndTexCoordScale(s32, s32, s32);
void GXSetTexCoordGen2(s32, s32, s32, u32, u8, u32);
void GXLoadTexObj(TexObj *, s32);
void GXSetIndTexOrder(s32, s32, s32);
void GXSetIndTexMtx(s32, f32 (*)[3], s8);
void GXSetTevIndWarp(s32, s32, u8, u8, s32);
void GXLoadTexMtxImm(Mtx, u32, s32);
void GXSetNumTexGens(u8);
void GXSetNumTevStages(u8);
void GXSetNumIndStages(u8);
void fn_800EA148(Mtx);
void fn_801A8B38(s32, s32);
void GXBegin(s32, s32, s32);
void GXSetTexCopySrc(u16, u16, u16, u16);
void GXSetTexCopyDst(u16, u16, s32, s32);
void GXCopyTex(void *, s32);
void GXPixModeSync(void);
void DCStoreRangeNoSync(void *, u32);
void fn_800E2288(void);
void fn_8000A76C(s32);
s32 fn_8019D630(void);
f64 fabs(f64);
f32 sinf(f32);
void fn_8019D768(Vec, Vec *);
void fn_8019D8A4(Vec *);

void fn_801A94E0(void)
{
    f32 ortho[4][4];

    fn_801A7E04();
    GXSetViewport(lbl_803381B0->viewportX, lbl_803381B0->viewportY, lbl_803381B0->viewportWidth,
                  lbl_803381B0->viewportHeight, 0.0f, 1.0f);
    GXSetScissor(lbl_803381B0->viewportX, lbl_803381B0->viewportY, lbl_803381B0->viewportWidth,
                 lbl_803381B0->viewportHeight);
    C_MTXOrtho(ortho, 0.0f, 448.0f, 0.0f, 512.0f, 0.0f, -100.0f);
    GXSetProjection(ortho, 1);
    GXLoadPosMtxImm((f32 (*)[4])((u8 *)lbl_803381B0 + 0x4E1BC), 0);
    GXSetCurrentMtx(0);
    GXSetZMode(0, 3, 0);
}

/* Sets up blending, vertex formats, textures and TEV stages for screen-space drawing (quads, strips or lines).
   `flags`: 1 colour per vertex, 2 no texture, 4 a second stage with the second channel's colour,
   0x10 indirect warp, 0x20 the texture at 0x8C, 0x80 a texture matrix. */
void fn_801A9614(s32 mode, s32 color, s32 srcFactor, s32 dstFactor, s32 texture, s32 flags)
{
    f32 warp[2][3];
    ColorWord color0;
    ColorWord color1;
    s32 source;
    s32 coord;
    s32 map;
    s32 tevStages;
    s32 indStages;
    TexObj *tex;

    color0.word = color;
    color1 = lbl_80338248->colorC8;
    if ((color & 0xFF) != 0xFF)
        GXSetBlendMode(1, srcFactor, dstFactor, 0);
    source = 0;
    if (flags & 1)
        source = 1;
    GXSetChanMatColor(4, color0.c);
    GXSetChanMatColor(5, color1.c);
    GXSetChanCtrl(4, 0, source, source, 0, 0, 2);
    GXSetChanCtrl(5, 0, source, source, 0, 0, 2);
    if (flags & 4)
        GXSetNumChans(2);
    else
        GXSetNumChans(1);
    lbl_80338248->noTexCoordsCF = 0;
    GXClearVtxDesc();
    if (flags & 1) {
        if (flags & 2) {
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(11, 1);
            lbl_80338248->noTexCoordsCF = 1;
        } else {
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(11, 1);
            GXSetVtxDesc(13, 1);
        }
    } else {
        if (flags & 2) {
            GXSetVtxDesc(9, 1);
            lbl_80338248->noTexCoordsCF = 1;
        } else {
            GXSetVtxDesc(9, 1);
            GXSetVtxDesc(13, 1);
        }
    }
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 3, 8);
    coord = 0;
    indStages = 0;
    map = 0;
    if (flags & 2) {
        GXSetTevOrder(0, 0xFF, 0xFF, 4);
        fn_801A8B38(0, mode);
        tevStages = 1;
    } else {
        if (flags & 0x10) {
            DCFlushRange(lbl_80338248->imageC4, lbl_80338248->sizeCC * lbl_80338248->sizeCC * 2);
            GXInitTexObj(&lbl_80338248->textures[2], lbl_80338248->imageC4, lbl_80338248->sizeCC,
                         lbl_80338248->sizeCC, 3, 0, 0, 0);
            GXSetIndTexCoordScale(0, 0, 0);
            GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
            GXLoadTexObj(&lbl_80338248->textures[2], 0);
            GXSetIndTexOrder(0, 0, 0);
            warp[0][0] = 0.5f;
            warp[0][1] = 0.0f;
            warp[0][2] = 0.0f;
            warp[1][0] = 0.0f;
            warp[1][1] = 0.5f;
            warp[1][2] = 0.0f;
            GXSetIndTexMtx(1, warp, 0);
            GXSetTevIndWarp(0, 0, 1, 0, 1);
            map = 1;
            indStages = 1;
            coord = 1;
        }
        if (flags & 0x80) {
            fn_800EA148(lbl_80338248->matrix94);
            GXLoadTexMtxImm(lbl_80338248->matrix94, 30, 1);
            GXSetTexCoordGen2(coord, 1, 4, 30, 0, 125);
        } else {
            GXSetTexCoordGen2(coord, 1, 4, 60, 0, 125);
        }
        tex = &lbl_80338248->textures[texture];
        if (flags & 0x20)
            tex = lbl_80338248->texture8C;
        if (flags & 4) {
            GXLoadTexObj(tex, map);
            GXSetTevOrder(0, coord, map, 4);
            GXSetTevColorIn(0, 8, 15, 15, 10);
            GXSetTevColorOp(0, 0, 0, 0, 1, 0);
            GXSetTevAlphaIn(0, 7, 0, 4, 7);
            GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
            GXSetTevOrder(1, 0xFF, 0xFF, 5);
            GXSetTevColorIn(1, 10, 15, 15, 0);
            GXSetTevColorOp(1, 1, 0, 0, 1, 0);
            GXSetTevAlphaIn(1, 7, 0, 4, 7);
            GXSetTevAlphaOp(1, 0, 0, 0, 1, 0);
            tevStages = 2;
        } else {
            GXLoadTexObj(tex, map);
            GXSetTevOrder(0, coord, map, 4);
            fn_801A8B38(0, mode);
            tevStages = 1;
        }
        coord++;
    }
    GXSetNumTexGens(coord);
    GXSetNumTevStages(tevStages);
    GXSetNumIndStages(indStages);
}

/* Draws a rectangle from (x0, y0) to (x1, y1), with texture coordinates unless the set-up left them out. */
void fn_801A9AE4(s16 x0, s16 y0, s16 x1, s16 y1, s16 s0, s16 t0, s16 s1, s16 t1)
{
    if (lbl_80338248->noTexCoordsCF == 0) {
        GXBegin(0x98, 0, 4);
        GXPosition3s16(x0, y0, 0);
        GXTexCoord2s16(s0, t0);
        GXPosition3s16(x1, y0, 0);
        GXTexCoord2s16(s1, t0);
        GXPosition3s16(x0, y1, 0);
        GXTexCoord2s16(s0, t1);
        GXPosition3s16(x1, y1, 0);
        GXTexCoord2s16(s1, t1);
    } else {
        GXBegin(0x98, 0, 4);
        GXPosition3s16(x0, y0, 0);
        GXPosition3s16(x1, y0, 0);
        GXPosition3s16(x0, y1, 0);
        GXPosition3s16(x1, y1, 0);
    }
}

/* Copies the frame buffer into `image`, at half size if `half` is 1, and makes `tex` a texture of it. */
void fn_801A9BEC(s32 format, TexObj *tex, void *image, s32 half)
{
    u16 width;
    u16 height;

    fn_800E2288();
    if (half == 1) {
        width = 0x100;
        height = 0xE0;
    } else {
        width = 0x200;
        height = 0x1C0;
    }
    GXSetTexCopySrc(0, 0, 0x200, 0x1C0);
    GXSetTexCopyDst(width, height, format, half);
    GXCopyTex(image, 0);
    GXPixModeSync();
    GXInitTexObj(tex, image, width, height, format, 0, 0, 0);
    DCStoreRangeNoSync((void *)0x805C8000, 0x80000);
}

void fn_801A9CAC(void)
{
}

void fn_801A9CB0(void)
{
}

void fn_801A9CB4(void)
{
    fn_801A94E0();
    fn_801A9614(0, 0xFFFFFF80, 4, 5, 0, 0);
    fn_801A9AE4(0, 0, 0x200, 0x1C0, 0, 0, 0x100, 0x100);
}

/* Sets value10A when `effect` has just been switched on. Then moves both bytes of every cell of the 16x16
   image by a random -1, 0 or 1 and keeps them within 0x7E to 0x82. */
void fn_801A9D14(s32 effect)
{
    s32 i, j;

    if (NEWLY_SET(effect))
        lbl_80338248->value10A = 0xA0;
    lbl_80338248->imageC4 = lbl_80338248->image1A0;
    lbl_80338248->sizeCC = 0x10;
    for (i = 0; i < lbl_80338248->sizeCC; i++) {
        for (j = 0; j < lbl_80338248->sizeCC; j++) {
            s32 cell = j % 4 + j / 4 * 16 + i % 4 * 4 + i / 4 * (lbl_80338248->sizeCC * 4);
            lbl_80338248->imageC4[cell * 2] += (s8)fn_8019D630() % 2;
            lbl_80338248->imageC4[cell * 2 + 1] += (s8)fn_8019D630() % 2;
            if (lbl_80338248->imageC4[cell * 2] > 0x82) lbl_80338248->imageC4[cell * 2] = 0x82;
            if (lbl_80338248->imageC4[cell * 2] < 0x7E) lbl_80338248->imageC4[cell * 2] = 0x7E;
            if (lbl_80338248->imageC4[cell * 2 + 1] > 0x82) lbl_80338248->imageC4[cell * 2 + 1] = 0x82;
            if (lbl_80338248->imageC4[cell * 2 + 1] < 0x7E) lbl_80338248->imageC4[cell * 2 + 1] = 0x7E;
        }
    }
}

/* Draws the first texture over the whole screen, warped by the 16x16 image, with value10A as its alpha. */
void fn_801A9F00(void)
{
    lbl_80338248->imageC4 = lbl_80338248->image1A0;
    lbl_80338248->sizeCC = 0x10;
    fn_801A94E0();
    fn_801A9614(0, lbl_80338248->value10A | 0xFFFF0000 | 0xFF00, 4, 5, 0, 0x10);
    fn_801A9AE4(0, 0, 0x200, 0x1C0, 0, 0, 0x100, 0x100);
}

void fn_801A9F80(void)
{
    fn_801A9BEC(1, &lbl_80338248->textures[1], (void *)0x805C8000, 0);
    fn_801A94E0();
    fn_801A9614(3, -1, 1, 0, 1, 0);
    fn_801A9AE4(0, 0, 0x200, 0x1C0, 0, 0, 0x100, 0x100);
    fn_800E2288();
}

void fn_801AA000(void)
{
    fn_801A9BEC(1, &lbl_80338248->textures[1], (void *)0x805C8000, 0);
    fn_8000A76C(0x808080FF);
    fn_801A94E0();
    fn_801A9614(0, 0xFFFFFF80, 0, 3, 1, 0);
    fn_801A9AE4(0, 0, 0x200, 0x1C0, 0, 0, 0x100, 0x100);
    fn_801A9614(0, 0x80808080, 1, 1, 1, 0);
    fn_801A9AE4(2, 2, 0x200, 0x1C0, 0, 0, 0x100, 0x100);
    fn_800E2288();
}

void fn_801AA0D0(void)
{
    fn_801A9BEC(4, &lbl_80338248->textures[1], (void *)0x805C8000, 0);
    fn_8000A76C(-1);
    fn_801A94E0();
    fn_801A9614(0, 0xFFFFFF80, 0, 3, 1, 0);
    fn_801A9AE4(0, 0, 0x200, 0x1C0, 0, 0, 0x100, 0x100);
    fn_800E2288();
}

/* When `effect` has just been switched on, raises the height field at the view point (the stored one, or
   one worked out from the player's position). Then steps
   the field once (each cell from its four neighbours and its own previous height) and
   writes the sine of every height into a texture of 4x4 tiles, two equal bytes a cell. */
void fn_801AA158(s32 effect)
{
    s16 i, j;
    f32 *src;
    f32 *dst;

    lbl_80338248->imageC4 = lbl_80338248->image21A0;
    lbl_80338248->sizeCC = 0x40;
    if (NEWLY_SET(effect)) {
        Vec at;
        Vec view;
        s16 x, y;
        if (lbl_80338248->flags & 1) {
            view = lbl_80338248->view;
        } else {
            GameEntity *player = &lbl_802C6280;
            at = *(Vec *)&player->transform.position;
            at.y += *(f32 *)((u8 *)player->value84 + 0x64);
            fn_8019D768(at, &view);
        }
        fn_8019D8A4(&view);
        x = view.x / 512.0f * lbl_80338248->sizeCC;
        y = view.y / 512.0f * lbl_80338248->sizeCC;
        lbl_80338248->current[y * lbl_80338248->sizeCC + x] = 180.0f;
    }
    if (lbl_80338248->current == lbl_80338248->heights[0]) {
        lbl_80338248->current = lbl_80338248->heights[1];
        src = lbl_80338248->heights[0];
        dst = lbl_80338248->heights[1];
    } else {
        lbl_80338248->current = lbl_80338248->heights[0];
        src = lbl_80338248->heights[1];
        dst = lbl_80338248->heights[0];
    }
    for (i = 0; i < lbl_80338248->sizeCC; i++) {
        for (j = 0; j < lbl_80338248->sizeCC; j++) {
            f32 v = 0.0f;
            if (i - 1 >= 0) v += src[(i - 1) * lbl_80338248->sizeCC + j];
            if (i + 1 < lbl_80338248->sizeCC) v += src[(i + 1) * lbl_80338248->sizeCC + j];
            if (j - 1 >= 0) v += src[i * lbl_80338248->sizeCC + j - 1];
            if (j + 1 < lbl_80338248->sizeCC) v += src[i * lbl_80338248->sizeCC + j + 1];
            v = v * 0.5f - dst[i * lbl_80338248->sizeCC + j];
            v = v * 99.0f / 100.0f;
            if (fabs(v) <= 0.5) v *= 0.5f;
            dst[i * lbl_80338248->sizeCC + j] = v;
        }
    }
    OSInitFastCast();
    for (i = 0; i < lbl_80338248->sizeCC; i++) {
        for (j = 0; j < lbl_80338248->sizeCC; j++) {
            f32 level;
            u8 value;
            s32 cell = (s16)(j % 4) + (s16)(j / 4) * 16 + (s16)(i % 4) * 4 + (s16)(i / 4) * (lbl_80338248->sizeCC * 4);
            level = sinf(lbl_80338248->current[i * lbl_80338248->sizeCC + j] * 3.1415927f / 180.0f) * 128.0f + 128.0f;
            OSf32tou8(&level, &value);
            lbl_80338248->imageC4[cell * 2] = value;
            lbl_80338248->imageC4[cell * 2 + 1] = value;
        }
    }
}
