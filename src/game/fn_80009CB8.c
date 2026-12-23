#include "game.h"

typedef f32 Mtx[3][4];

typedef struct Line {
    u8 pad0[0x18];
    GameVec3 start;
    GameVec3 end;
    u8 pad30[0x18];
    union {
        u32 rgba;
        u8 bytes[4];
    } colors[2];
    u8 pad50[8];
    u32 width;
    u8 pad5C[8];
    s32 blendType;
    s32 srcFactor;
    s32 dstFactor;
    s32 logicOp;
} Line;

typedef union {
    f32 f;
    u32 u;
} Pipe;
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
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
f32 fn_800E9124(const GameVec3 *, const GameVec3 *);
f32 fn_800E9254(const GameVec3 *, const GameVec3 *);
void PSMTXRotRad(Mtx, char, f32);
void PSMTXIdentity(Mtx);
void PSMTXConcat(Mtx, Mtx, Mtx);
void PSMTXMultVec(Mtx, GameVec3 *, GameVec3 *);
void PSVECSubtract(const GameVec3 *, const GameVec3 *, GameVec3 *);
void PSVECAdd(const GameVec3 *, const GameVec3 *, GameVec3 *);

/* Draws the line from `start` to `end` as a four-vertex primitive, offset by `width` to each side. GXWGFifo is declared
   as an unsized array, a matching aid: a scalar would be addressed as small data. */
void fn_80009CB8(Line *line)
{
    GameVec3 side;
    GameVec3 corner0;
    GameVec3 corner1;
    GameVec3 corner2;
    GameVec3 corner3;
    GameVec3 angle;
    Mtx rotX;
    Mtx rotY;
    Mtx rotZ;
    Mtx m;

    fn_8000A3F0((u8 *)lbl_803381B0 + 0x4E1BC, 0, 0, 0, 0);
    GXSetCullMode(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(11, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 11, 1, 5, 0);
    if (line->colors[0].bytes[3] != 0xFF) {
        GXSetBlendMode(line->blendType, line->srcFactor, line->dstFactor, line->logicOp);
    }
    angle.y = fn_800E91BC(&lbl_803381B0->position1AB8, &lbl_803381B0->position19E8);
    angle.x = -(fn_800E9124(&line->end, &line->start) - 1.5707964f);
    angle.z = fn_800E9254(&line->end, &line->start) - 1.5707964f;
    PSMTXRotRad(rotX, 'x', angle.x);
    PSMTXRotRad(rotY, 'y', angle.y);
    PSMTXRotRad(rotZ, 'z', angle.z);
    PSMTXIdentity(m);
    PSMTXConcat(rotY, m, m);
    PSMTXConcat(rotZ, m, m);
    PSMTXConcat(rotX, m, m);
    side.x = line->width;
    side.y = 0.0f;
    side.z = 0.0f;
    PSMTXMultVec(m, &side, &side);
    PSVECSubtract(&line->start, &side, &corner0);
    PSVECAdd(&line->start, &side, &corner1);
    PSVECSubtract(&line->end, &side, &corner2);
    PSVECAdd(&line->end, &side, &corner3);
    GXBegin(0x98, 0, 4);
    GXPosition3f32(corner0.x, corner0.y, corner0.z);
    GXColor1u32(line->colors[0].rgba);
    GXPosition3f32(corner1.x, corner1.y, corner1.z);
    GXColor1u32(line->colors[0].rgba);
    GXPosition3f32(corner2.x, corner2.y, corner2.z);
    GXColor1u32(line->colors[1].rgba);
    GXPosition3f32(corner3.x, corner3.y, corner3.z);
    GXColor1u32(line->colors[1].rgba);
}
