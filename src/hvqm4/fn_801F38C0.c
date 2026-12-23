/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_helpers.h"

void fn_801F18E4(u8* dst, s32 dstStride, u8* src, s32 srcStride);
void fn_801F1908(u8* dst, s32 dstStride, u8* src, s32 srcStride);
void fn_801F1A2C(u8* dst, s32 dstStride, u8* src, s32 srcStride);
void fn_801F1B40(u8* dst, s32 dstStride, u8* src, s32 srcStride);
void fn_801F2F40(Hvqm4State* state, MCPlane* mc, s32 x, s32 y);
void fn_801F3148(Hvqm4State* state, MCPlane* mc);
void fn_801F32F8(Hvqm4VideoContext* seq, MCPlane* mc);

static inline void initMCHandler(Hvqm4State* state, MCPlane* mc, u8* present, u8* past, u8* future) {
    s32 i;
    for (i = 0; i < 3; i++) {
        mc[i].rle = 0;
        mc[i].pbDc = 0x7F;
        mc[i].present = present;
        mc[i].past = past;
        mc[i].future = future;
        mc[i].curRow = mc[i].curBlock = (BlockData*)state->planes[i].firstBlock;
        mc[i].hStride = 8 >> state->planes[i].shiftX;
        mc[i].vStride = (8 >> state->planes[i].shiftY) * state->planes[i].width;
        mc[i].pbPerMcbX = state->planes[i].stepX;
        mc[i].stride = state->planes[i].paddedWidth * state->planes[i].stepY;
        present += state->planes[i].pixelCount;
        past += state->planes[i].pixelCount;
        future += state->planes[i].pixelCount;
    }
}

static inline void resetMCHandler(Hvqm4State* state, MCPlane* mc, u8* present) {
    s32 i;
    for (i = 0; i < 3; i++) {
        mc[i].present = present;
        mc[i].curRow = mc[i].curBlock = (BlockData*)state->planes[i].firstBlock;
        present += state->planes[i].pixelCount;
    }
}

static inline void setMCTop(MCPlane* mc) {
    s32 i;
    for (i = 0; i < 3; i++) {
        mc[i].top = mc[i].present;
    }
}

static inline void setMCTarget(MCPlane* mc, s32 reference) {
    s32 i;
    if (reference == 0) {
        for (i = 0; i < 3; i++) {
            mc[i].target = mc[i].past;
        }
    } else {
        for (i = 0; i < 3; i++) {
            mc[i].target = mc[i].future;
        }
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


/* `s32 count` and `i` declared first give the original's register order; `x * 2 - -mvH` gives its
   add operand order (plain `x * 2 + mvH` is canonicalized to `add rD,mvH,x2`). Matching aids. */
static inline void MotionComp(Hvqm4State* state, MCPlane* mc, s32 x, s32 y) {
    s32 i;
    Hvqm4Plane* plane;
    s32 j;
    s32 px;
    s32 hx;
    s32 hy;
    u8* src;
    u32* offsets;
    s32 count;
    s32 py;
    MCPlane* m;
    for (i = 0; i < 3; i++) {
        m = &mc[i];
        plane = &state->planes[i];
        offsets = plane->pixelOffsets;
        j = 0;
        px = x >> plane->shiftX;
        py = y >> plane->shiftY;
        count = plane->stepArea;
        hx = px & 1;
        hy = py & 1;
        src = &m->target[(py >> 1) * plane->width + (px >> 1)];
        for (; j < count; j++) {
            u32 pb = *offsets++;
            _MotionComp(m->top + pb, plane->width, src + pb, plane->width, hx, hy);
        }
    }
}

static inline u32 getBitW(Hvqm4Bitstream* s) {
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
static inline void getMVector(s32* v, Hvqm4Bitstream* buf, s32 residual) {
    s32 max = 1 << (residual + 5);
    s32 value = decodeHuff(buf) << residual;
    s32 k;
    for (k = residual - 1; k >= 0; k--) {
        value += getBitW(buf) << k;
    }
    *v += value;
    if (*v >= max) {
        *v -= max << 1;
    } else if (*v < -max) {
        *v += max << 1;
    }
}
void fn_801F38C0(Hvqm4VideoContext* seq, u8* present, u8* past, u8* future) {
    Hvqm4State* state = (Hvqm4State*)seq->work;
    MCPlane mc[3];
    s32 mvH;
    s32 y;
    s32 mvV;
    s32 reference;
    s32 x;
    initMCHandler(state, mc, present, past, future);
    fn_801F32F8(seq, mc);
    resetMCHandler(state, mc, present);
    reference = -1;
    for (y = 0; y < seq->height; y += 8) {
        setMCTop(mc);
        for (x = 0; x < seq->width; x += 8) {
            u8 bits = mc[0].curBlock->type;
            s32 newRef = (bits >> 5) & 3;
            if (newRef == 0) {
                fn_801F3148(state, mc);
            } else {
                s32 ref = newRef - 1;
                if (ref != reference) {
                    reference = ref;
                    setMCTarget(mc, ref);
                    mvV = 0;
                    mvH = 0;
                }
                getMVector(&mvH, &state->mvH, state->mcResidualH[reference]);
                getMVector(&mvV, &state->mvV, state->mcResidualV[reference]);
                if (((bits >> 4) & 1) == 0) {
                    fn_801F2F40(state, mc, x * 2 - -mvH, y * 2 - -mvV);
                } else {
                    MotionComp(state, mc, x * 2 - -mvH, y * 2 - -mvV);
                }
            }
            setMCNextBlk(mc);
        }
        setMCDownBlk(mc);
    }
}
