/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_codec.h"

extern s32 lbl_80336B28[16];

typedef struct State {
    Hvqm4Plane planes[3];
    Hvqm4HuffmanTable trees[6];
    BitBufferWithTree dcValues[3];
    BitBufferWithTree dcRle[3];
    BitBufferWithTree bufTree0[3];
    BitBufferWithTree basisNum[2];
    BitBufferWithTree basisNumRun[2];
    Fixvl fixvl[3];
    BitBufferWithTree mvH;
    BitBufferWithTree mvV;
    BitBufferWithTree mcbProc;
    BitBufferWithTree mcbType;
    u16 hNest;
    u16 vNest;
    u8 isLandscape;
    u8 nest[70 * 38];
    u8 nestMin[70 * 38];
    u8 nestMax[70 * 38];
    s32 dcMax;
    s32 dcMin;
    u8 unkShift;
    u8 dcShift;
    u8 mcResidualH[2];
    u8 mcResidualV[2];
    u8 pad[2];
} State;
static inline s32 getBit(BitBuffer* s) {
    s32 bit = s->bitIndex;
    u32 word;
    u32 value;
    if (bit < 0) {
        word = *s->next++;
        s->bits = word;
        bit = 31;
    } else {
        word = s->bits;
    }
    value = word >> bit;
    s->bitIndex = bit - 1;
    return value & 1;
}
static inline s32 decodeHuff(BitBufferWithTree* s) {
    Hvqm4Tree* tree = s->tree;
    BitBuffer* b = &s->buf;
    s32 pos = tree->root;
    while (pos >= 0x100) {
        pos = tree->array[getBit(b)][pos];
    }
    return tree->array[0][pos];
}
s32 fn_801F12C8(State* state, s32* result, u32 planeIdx) {
    u16 hNest;
    u8* base;
    u32 bits;
    u32 xShift;
    u32 yShift;
    s32 lo;
    u32 offset;
    u8* q;
    s32 top;
    u8* p;
    s32 xs;
    s32 ys;
    u32 inverse;
    s32 sum;
    s32 v;
    s32 w;
    hNest = state->hNest;
    {
        u8 hi = *state->fixvl[planeIdx].ptr++;
        bits = ((hi << 8) & 0xFF00) | *state->fixvl[planeIdx].ptr++;
    }
    if (state->isLandscape != 0) {
        offset = (bits & 0x3F) + ((bits >> 6) & 0x1F) * hNest;
        xShift = (bits >> 11) & 1;
        yShift = (bits >> 12) & 1;
    } else {
        offset = ((bits >> 6) & 0x1F) + (bits & 0x3F) * hNest;
        xShift = (bits >> 12) & 1;
        yShift = (bits >> 11) & 1;
    }
    base = (u8*)state + offset;
    p = base + 0x6CC5;
    xs = 1 << (xShift << 1);
    ys = hNest << (yShift << 1);
    lo = p[0];
    if (p[xs] < lo) lo = p[xs];
    q = p + ys;
    v = q[0]; if (v < lo) lo = v;
    if (q[xs] < lo) lo = q[xs];
    p = base + 0x7729;
    top = p[0];
    v = p[xs]; if (v > top) top = v;
    p += ys;
    v = p[0]; if (v > top) top = v;
    v = p[xs]; if (v > top) top = v;
    inverse = (decodeHuff(&state->bufTree0[planeIdx]) + ((bits >> 13) & 3)) * lbl_80336B28[top - lo];
    if (bits & 0x8000) inverse = -inverse;
    {
        u8* a;
        u8* d;
        u8* c;
        u8* b;
        u8* row;
        s32 sy;
        s32 sx;
        row = base + 0x6261;
        sx = 1 << xShift;
        sy = hNest << yShift;
        v = inverse * *row;
        result[0] = v;
        sum = v;
        a = row + sx;
#define STEP(i, e) v = inverse * (e); result[i] = v; sum += v;
        STEP(1, *a)
        a += sx;
        STEP(2, *a)
        STEP(3, a[sx])
        row += sy;
        STEP(4, *row)
        b = row + sx;
        STEP(5, *b)
        b += sx;
        STEP(6, *b)
        STEP(7, b[sx])
        row += sy;
        STEP(8, *row)
        c = row + sx;
        STEP(9, *c)
        c += sx;
        STEP(10, *c)
        STEP(11, c[sx])
        d = row + sy;
        STEP(12, *d)
        d += sx;
        STEP(13, *d)
        d += sx;
        STEP(14, *d)
        STEP(15, d[sx])
    }
    return sum >> 4;
}
