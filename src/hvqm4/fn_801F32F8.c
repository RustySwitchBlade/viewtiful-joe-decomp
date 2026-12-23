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

/* MCB type transitions, indexed [bit][previous type]. const lets the table load be scheduled
   past the bitIndex store, as in the original. */
extern const s32 lbl_8020E374[2][3];

void fn_801F1CB4(State* state, MCPlane* mc, s32 proc, s32 type);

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
    value = (word >> bit) & 1;
    word = bit - 1;
    s->bitIndex = word;
    return value;
}

static inline s32 decodeHuff(BitBufferWithTree* s) {
    Hvqm4Tree* tree = s->tree;
    s32 pos = tree->root;
    while (pos >= 0x100) {
        pos = tree->array[getBit(&s->buf)][pos];
    }
    return tree->array[0][pos];
}

static inline s32 decodeUOvfSym(BitBufferWithTree* s, s32 max) {
    s32 sum = 0;
    s32 value;
    do {
        value = decodeHuff(s);
        sum += value;
    } while (value >= max);
    return sum;
}

static inline s32 decodeSOvfSym(BitBufferWithTree* s, s32 min, s32 max) {
    s32 sum = 0;
    s32 value;
    do {
        value = decodeHuff(s);
        sum += value;
    } while (min >= value || value >= max);
    return sum;
}

static inline void setMCTop(MCPlane* mc) {
    s32 i;
    for (i = 0; i < 3; i++) {
        mc[i].top = mc[i].present;
    }
}

static inline void setMCNextBlk(MCPlane* mc) {
    s32 i;
    for (i = 0; i < 3; i++) {
        mc[i].top += mc[i].hStride;
        mc[i].curBlock += mc[i].pbPerMcbX;
    }
}

static inline void setMCDownBlk(MCPlane* mc) {
    s32 i;
    for (i = 0; i < 3; i++) {
        mc[i].present += mc[i].vStride;
        mc[i].curBlock = mc[i].curRow = mc[i].curRow + mc[i].stride;
    }
}

static inline void reset_PB_dc(MCPlane* mc) {
    mc[0].pbDc = 0x7F;
    mc[1].pbDc = 0x7F;
    mc[2].pbDc = 0x7F;
}

static inline void decode_PB_dc(State* state, MCPlane* mc) {
    s32 i;
    for (i = 0; i < 3; i++) {
        MCPlane* m = &mc[i]; Hvqm4Plane* plane = &state->planes[i];
        s32 j;
        s32 n = plane->stepArea;
        u16* mcb = plane->blockOffsets;
        for (j = 0; j < n; j++) {
            u32 off = *mcb++;
            m->curBlock[off].value = m->pbDc += decodeSOvfSym(&state->dcValues[i], state->dcMin, state->dcMax);
        }
    }
}

/* getBit written straight into `out`. Matching aid: with the inline function, procValue is
   coalesced with getBit's `value` temporary and takes its allocation priority (r23, not r27). */
#define GETBIT_INTO(s, out)                                                                   \
    do {                                                                                      \
        s32 bit_ = (s)->bitIndex;                                                             \
        u32 word_;                                                                            \
        if (bit_ < 0) {                                                                       \
            word_ = *(s)->next++;                                                             \
            (s)->bits = word_;                                                                \
            bit_ = 31;                                                                        \
        } else {                                                                              \
            word_ = (s)->bits;                                                                \
        }                                                                                     \
        {                                                                                     \
            u32 v_ = (word_ >> bit_) & 1;                                                     \
            word_ = bit_ - 1;                                                                 \
            (s)->bitIndex = word_;                                                            \
            out = v_;                                                                         \
        }                                                                                     \
    } while (0)
#define UOVF(s, out) do { s32 v_; out = 0; do { v_ = decodeHuff(s); out += v_; } while (v_ >= 0xFF); } while (0)

#pragma inline_max_size(20000)
static inline void spread(Hvqm4VideoContext* seq, MCPlane* mc, State* state) {
    s32 y;
    s32 x;
    s32 typeCount;
    s32 procCount;
    s32 procValue;
    s32 typeValue;
    if (*(volatile u32*)&state->mcbProc.buf.next) {
        GETBIT_INTO(&state->mcbProc.buf, procValue);
        UOVF(&state->mcbProc, procCount);
    }
    if (*(volatile u32*)&state->mcbType.buf.next) {
        typeValue = getBit(&state->mcbType.buf) << 1;
        typeValue |= getBit(&state->mcbType.buf);
        UOVF(&state->mcbType, typeCount);
    }
    for (y = 0; y < seq->height; y += 8) {
        setMCTop(mc);
        for (x = 0; x < seq->width; x += 8) {
            if (typeCount == 0) {
                typeValue = lbl_8020E374[getBit(&state->mcbType.buf)][typeValue];
                UOVF(&state->mcbType, typeCount);
            }
            --typeCount;
            if (typeValue == 0) {
                decode_PB_dc(state, mc);
                fn_801F1CB4(state, mc, 0, typeValue);
            } else {
                reset_PB_dc(mc);
                if (procCount == 0) {
                    procValue ^= 1;
                    UOVF(&state->mcbProc, procCount);
                }
                --procCount;
                fn_801F1CB4(state, mc, procValue, typeValue);
            }
            setMCNextBlk(mc);
        }
        setMCDownBlk(mc);
    }
}
#pragma always_inline off
void fn_801F32F8(Hvqm4VideoContext* seq, MCPlane* mc) {
    State* state = (State*)seq->work;
    spread(seq, mc, state);
}
