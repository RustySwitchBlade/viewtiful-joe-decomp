/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_codec.h"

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

extern s32 lbl_80336B28[16];

static inline u32 getBit(BitBuffer* s) {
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
    Hvqm4Tree* table = s->tree;
    BitBuffer* b = &s->buf;
    s32 pos = table->root;
    while (pos >= 0x100) {
        pos = table->array[getBit(b)][pos];
    }
    return table->array[0][pos];
}

/* One nest sample: the high nibble, stored and folded into min/max. */
#define GET(i)                 \
    v = (*p >> 4) & 0xF;       \
    basis[i] = v;              \
    if (v > max) {             \
        max = v;               \
    } else if (v < min) {      \
        min = v;               \
    }

/* GetMCAotBasis. The nest pointer is advanced in place, as in the reference decoder. */
u32 fn_801F29C8(State* state, u8* basis, s32* sum, u8* nest, s32 stride, u32 planeIdx) {
    u8 hi;
    u8 lo;
    u32 bits;
    s32 sx;
    s32 sy;
    s32 min;
    s32 max;
    s32 v;
    u8* p;
    u32 result;

    hi = *state->fixvl[planeIdx].ptr++;
    lo = *state->fixvl[planeIdx].ptr++;
    bits = (hi << 8) | lo;
    /* 0x003F: 6-bit offset, 0x07C0: 5-bit offset, 0x0800 / 0x1000: step doubling,
       0x6000: added to the sum, 0x8000: negate. */
    if (state->isLandscape != 0) {
        nest += ((bits & 0x7C0) >> 6) * stride + (bits & 0x3F);
        sx = 1 << ((bits >> 11) & 1);
        sy = stride << ((bits >> 12) & 1);
    } else {
        nest += (bits & 0x3F) * stride + ((bits & 0x7C0) >> 6);
        sx = 1 << ((bits >> 12) & 1);
        sy = stride << ((bits >> 11) & 1);
    }

    p = nest;
    v = (*p >> 4) & 0xF;
    basis[0] = v;
    min = max = v;
    p += sx;
    GET(1)
    p += sx;
    GET(2)
    p += sx;
    GET(3)
    nest += sy;
    p = nest;
    GET(4)
    p += sx;
    GET(5)
    p += sx;
    GET(6)
    p += sx;
    GET(7)
    nest += sy;
    p = nest;
    GET(8)
    p += sx;
    GET(9)
    p += sx;
    GET(10)
    p += sx;
    GET(11)
    nest += sy;
    p = nest;
    GET(12)
    p += sx;
    GET(13)
    p += sx;
    GET(14)
    p += sx;
    GET(15)

    *sum += decodeHuff(&state->bufTree0[planeIdx]);
    result = (*sum + ((bits >> 13) & 3)) * lbl_80336B28[max - min];
    if (bits & 0x8000) {
        result = -result;
    }
    return result;
}
