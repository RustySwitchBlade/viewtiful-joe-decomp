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
    s16 s;
    u32 u;
} Pipe;
extern volatile Pipe GXWGFifo[];
#define FIFO GXWGFifo[0]

static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    FIFO.s = x;
    FIFO.s = y;
    FIFO.s = z;
}
static inline void GXColor1u32(u32 c) {
    FIFO.u = c;
}

void fn_8000A54C(s32);
void GXClearVtxDesc(void);
void GXSetVtxDesc(s32, s32);
void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
void GXSetBlendMode(s32, s32, s32, s32);
void GXBegin(s32, s32, s32);

/* Draws the polygon's four corners as a four-vertex primitive, with s16 positions. GXWGFifo is declared as an
   unsized array, a matching aid: a scalar would be addressed as small data. */
void fn_8000A1E0(Polygon *polygon)
{
    fn_8000A54C(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    if (polygon->colors[0].bytes[3] != 0xFF) {
        GXSetBlendMode(polygon->blendType, polygon->srcFactor, polygon->dstFactor, polygon->logicOp);
    }
    GXBegin(0x98, 0, 4);
    GXPosition3s16(polygon->vertices[0].x, polygon->vertices[0].y, polygon->vertices[0].z);
    GXColor1u32(polygon->colors[0].rgba);
    GXPosition3s16(polygon->vertices[1].x, polygon->vertices[1].y, polygon->vertices[1].z);
    GXColor1u32(polygon->colors[1].rgba);
    GXPosition3s16(polygon->vertices[2].x, polygon->vertices[2].y, polygon->vertices[2].z);
    GXColor1u32(polygon->colors[2].rgba);
    GXPosition3s16(polygon->vertices[3].x, polygon->vertices[3].y, polygon->vertices[3].z);
    GXColor1u32(polygon->colors[3].rgba);
}
