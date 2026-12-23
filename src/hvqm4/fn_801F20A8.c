/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_codec.h"
#include "hvqm4_video.h"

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

/* Two spellings here decide the match (neither is a loop or an unused variable):
   - the `void*` parameter converted to `BitBuffer*`: the frontend cannot propagate a copy through the pointer conversion,
     so the buffer address `&state->dcValues[planeIdx].buf` keeps its own register (the original's r7);
   - the chained refill `word = s->bits = *s->next++;`: the loaded word is copied into `word`, which has a second
     definition in the else arm, so the copy survives to register colouring and is coalesced there. The coalesced-away
     node stays in the neighbour lists and gives `max` the 29th neighbour it needs to be coloured first (r0). */
static inline u32 getBit(void* p) {
    BitBuffer* s = p;
    s32 bit = s->bitIndex;
    u32 word;
    u32 value;
    if (bit < 0) {
        word = s->bits = *s->next++;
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

void fn_801F18E4(u8* dst, s32 dstStride, u8* src, s32 srcStride);
void fn_801F1908(u8* dst, s32 dstStride, u8* src, s32 srcStride);
void fn_801F1A2C(u8* dst, s32 dstStride, u8* src, s32 srcStride);
void fn_801F1B40(u8* dst, s32 dstStride, u8* src, s32 srcStride);

static inline void _MotionComp(u8* dst, s32 dstStride, u8* src, s32 srcStride, s32 hx, s32 hy) {
    if (hy) {
        if (hx) {
            fn_801F1B40(dst, dstStride, src, srcStride);
        } else {
            fn_801F1A2C(dst, dstStride, src, srcStride);
        }
    } else {
        if (hx) {
            fn_801F1908(dst, dstStride, src, srcStride);
        } else {
            fn_801F18E4(dst, dstStride, src, srcStride);
        }
    }
}

extern u8 lbl_80336928[512];
extern s32 lbl_80336B68[512];

s32 fn_801F2DB4(State* state, s32* result, u8* nest, s32 stride, u32 planeIdx);
s32 fn_801F2750(State* state, s32* result, u8 numBases, u8* nest, s32 stride, u32 planeIdx);

static inline s32 decodeSOvfSym(BitBufferWithTree* s, s32 min, s32 max) {
    s32 sum = 0;
    s32 sym;
    do {
        sym = decodeHuff(s);
        sum += sym;
    } while (min >= sym || sym >= max);
    return sum;
}

void fn_801F20A8(State* state, u8* dst, u8* src, s32 stride, u8 type, u8* nest, s32 hNest, u32 planeIdx, s32 hx, s32 hy) {
    s32 result[16];
    s32 diff[16];
    u8 m[16];
    s32 aot;
    --type;
    if (type == 1) {
        aot = fn_801F2DB4(state, result, nest, hNest, planeIdx);
    } else {
        aot = fn_801F2750(state, result, type, nest, hNest, planeIdx);
    }
    _MotionComp(m, 4, src, stride, hx, hy);
    {
    s32 i;
    s32 v;
    s32 mean;
    s32 x;
    s32 factor;
    s32 delta;
    s32 shift;
    s32 max;
    s32 min;
    mean = (m[0] + m[1] + m[2] + m[3] + m[4] + m[5] + m[6] + m[7] + m[8] + m[9] + m[10] + m[11] + m[12] + m[13] + m[14] + m[15] + 8) >> 4;
    max = min = m[0] - mean;
    diff[0] = min;
    v = m[1] - mean; diff[1] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[2] - mean; diff[2] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[3] - mean; diff[3] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[4] - mean; diff[4] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[5] - mean; diff[5] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[6] - mean; diff[6] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[7] - mean; diff[7] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[8] - mean; diff[8] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[9] - mean; diff[9] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[10] - mean; diff[10] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[11] - mean; diff[11] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[12] - mean; diff[12] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[13] - mean; diff[13] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[14] - mean; diff[14] = v; if (v < min) min = v; else if (v > max) max = v;
    v = m[15] - mean; diff[15] = v; if (v < min) min = v; else if (v > max) max = v;
    shift = state->unkShift;
    delta = ((decodeSOvfSym(&state->dcValues[planeIdx], state->dcMin, state->dcMax) >> state->dcShift) << shift) - aot;
    factor = lbl_80336B68[max - min] * (decodeSOvfSym(&state->dcValues[planeIdx], state->dcMin, state->dcMax) >> state->dcShift);
    for (i = 0; i < 16; i++) {
        result[i] += delta + diff[i] * factor;
    }
    for (i = 0; i < 16; i += 4) {
        dst[0] = lbl_80336928[m[i] + (result[i] >> shift) + 128];
        for (x = 1; x < 4; x++) {
            dst[x] = lbl_80336928[m[i + x] + (result[i + x] >> shift) + 128];
        }
        dst += stride;
    }
    }
}
