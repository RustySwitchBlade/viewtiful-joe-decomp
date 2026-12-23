#include "game.h"

/* fn_8000C1A8 and fn_8000C398 share this file: their constants run back to back in the
   original (0x801F7100..0x801F7118), with no padding between them. */
typedef struct Descriptor { s16 count; s16 more; u8 *source; } Descriptor;
extern Descriptor lbl_80213FD8[];
extern u8 *lbl_80263340[];
extern s8 lbl_80263390[][0x24];
void fn_8000C398(u8 *item);
void GXBegin(int a, int b, int c);
typedef union { s8 s8v; s16 s16v; } Pipe;
/* Unsized, a matching aid: a scalar would be addressed as small data. */
extern volatile Pipe GXWGFifo[];
#define FIFO GXWGFifo[0]

static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    FIFO.s16v = x;
    FIFO.s16v = y;
    FIFO.s16v = z;
}
static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    FIFO.s8v = r;
    FIFO.s8v = g;
    FIFO.s8v = b;
    FIFO.s8v = a;
}
static inline void GXTexCoord2s16(s16 s, s16 t) {
    FIFO.s16v = s;
    FIFO.s16v = t;
}
#define VERTEX(px, py, s, t)    \
    GXPosition3s16(px, py, 0);  \
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF); \
    GXTexCoord2s16(s, t);

/* Draws the prompt's message lines from `base` on, one textured quad per glyph, each
   line 24 pixels below the last, advancing by 5/6 of each glyph's width. */
void fn_8000C1A8(s32 base) {
    s16 i = 0;
    Descriptor *d;

    do {
        s32 m = base + i;
        s16 y = i * 0x18 + 200;
        s16 x = 30;
        u8 *item = lbl_80263340[m];
        s32 j;
        d = &lbl_80213FD8[m];
        for (j = 0; j < d->count; j++) {
            s16 right, bottom;
            fn_8000C398(item);
            item += 0x120;
            GXBegin(0x80, 0, 4);
            right = x + 0x14;
            bottom = y + 0x18;
            VERTEX(x, y, 0, 0)
            VERTEX(right, y, 0x18, 0)
            VERTEX(right, bottom, 0x18, 0x18)
            VERTEX(x, bottom, 0, 0x18)
            x = (f32)x + (f32)lbl_80263390[m][j] * 0.8333333f;
        }
        i++;
    } while (d->more != 0);
}

typedef f32 Mtx[3][4];
typedef struct { u8 opaque[0x20]; } GXTexObj;
void GXSetNumTexGens(u8);
void GXInitTexObj(GXTexObj *, void *, u16, u16, s32, s32, s32, s32);
void GXInitTexObjLOD(GXTexObj *, s32, s32, f32, f32, f32, s32, s32, s32);
void GXLoadTexObj(GXTexObj *, u32);
void PSMTXScale(Mtx, f32, f32, f32);
void GXLoadTexMtxImm(Mtx, u32, s32);
void GXSetTexCoordGen2(u32, u32, u32, u32, s32, u32);
void GXClearVtxDesc(void);
void GXSetVtxDesc(u32, u32);
void GXSetVtxAttrFmt(u32, u32, u32, u32, u32);

void fn_8000C398(u8 *image) {
    Mtx matrix;
    GXTexObj texture;

    GXSetNumTexGens(1);
    GXInitTexObj(&texture, image, 24, 24, 0, 0, 0, 0);
    GXInitTexObjLOD(&texture, 1, 1, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    GXLoadTexObj(&texture, 0);
    PSMTXScale(matrix, 10.666667f, 10.666667f, 1.0f);
    GXLoadTexMtxImm(matrix, 0x1E, 1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    GXSetVtxAttrFmt(0, 13, 1, 3, 8);
}
