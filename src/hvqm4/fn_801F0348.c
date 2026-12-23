/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_codec.h"

static inline u32 getBit(void* p) {
    BitBuffer* s = p;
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
    Hvqm4Tree* tree = s->tree; BitBuffer* b = &s->buf; s32 pos = tree->root;
    while (pos >= 0x100) {
        pos = tree->array[getBit(b)][pos];
    }
    return tree->array[0][pos];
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

static inline s32 getDeltaDC(Hvqm4State* state, s32 planeIdx, s32* rle) {
    if (*rle == 0) {
        s32 delta = decodeSOvfSym((BitBufferWithTree*)&state->dcValues[planeIdx], state->dcMin, state->dcMax);
        if (delta == 0) {
            *rle = decodeHuff((BitBufferWithTree*)&state->dcRle[planeIdx]);
        }
        return delta;
    }
    --*rle;
    return 0;
}

void fn_801F0348(Hvqm4State* state) {
    s32 i;
    for (i = 0; i < 3; i++) {
        BlockData* curr;
        BlockData* prev;
        s32 rle;
        s32 value;
        s32 hBlocks;
        s32 x;
        s32 y;
        s32 safe;
        safe = state->planes[i].paddedWidth;
        hBlocks = state->planes[i].blockWidth;
        curr = (BlockData*)state->planes[i].firstBlock;
        y = state->planes[i].blockHeight;
        rle = 0;
        for (; y > 0; y--) {
            value = (prev = curr - safe)->value;
            for (x = hBlocks; x > 0; x--) {
                s32 delta = getDeltaDC(state, i, &rle);
                s32 t;
                s32 top;
                t = value + delta;
                top = (++prev)->value;
                (curr++)->value = t;
                /* the next prediction is the mean of the left (current) and top values */
                value = (top + (u8)t + 1) >> 1;
            }
            curr += 2;
        }
    }
}
