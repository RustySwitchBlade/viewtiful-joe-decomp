#include "game.h"

typedef struct Polygon {
    u8 pad0[0x18];
    GameVec3 vertices[4];
    union {
        u32 rgba;
        u8 bytes[4];
    } colors[4];
    u8 pad58[0xC];
    s32 blendType;
    s32 srcFactor;
    s32 dstFactor;
    s32 logicOp;
} Polygon;

typedef union {
    f32 f;
    u32 u;
} Pipe;
/* Unsized, a matching aid: a scalar would be addressed as small data. */
extern volatile Pipe GXWGFifo[];
#define FIFO GXWGFifo[0]

static inline void GXPosition3f32(f32 x, f32 y, f32 z) {
    FIFO.f = x;
    FIFO.f = y;
    FIFO.f = z;
}
static inline void GXColor1u32(u32 c) {
    FIFO.u = c;
}

void fn_8000A3F0(void *, s32, s32, s32, s32);
void GXSetCullMode(s32);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXBegin(s32, s32, s32);

void fn_8000A090(Polygon *triangle)
{
    fn_8000A3F0((u8 *)lbl_803381B0 + 0x4E1BC, 0, 0, 0, 0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    if (triangle->colors[0].bytes[3] != 0xFF) {
        GXSetBlendMode(triangle->blendType, triangle->srcFactor, triangle->dstFactor, triangle->logicOp);
    }
    GXBegin(0x98, 0, 4);
    GXPosition3f32(triangle->vertices[0].x, triangle->vertices[0].y, triangle->vertices[0].z);
    GXColor1u32(triangle->colors[0].rgba);
    GXPosition3f32(triangle->vertices[1].x, triangle->vertices[1].y, triangle->vertices[1].z);
    GXColor1u32(triangle->colors[1].rgba);
    GXPosition3f32(triangle->vertices[2].x, triangle->vertices[2].y, triangle->vertices[2].z);
    GXColor1u32(triangle->colors[2].rgba);
    GXPosition3f32(triangle->vertices[3].x, triangle->vertices[3].y, triangle->vertices[3].z);
    GXColor1u32(triangle->colors[3].rgba);
}
