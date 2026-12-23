/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_codec.h"

static inline u32 getBit(Hvqm4Bitstream* s) {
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

static inline s32 decodeHuff(Hvqm4Bitstream* s) {
    Hvqm4Tree* tree = (Hvqm4Tree*)s->table;
    s32 pos = tree->root;
    while (pos >= 0x100) {
        pos = tree->array[getBit(s)][pos];
    }
    return tree->array[0][pos];
}


void fn_801F008C(Hvqm4State* state) {
    s16 num; s32 run = 0;
    {
        u8* dst = (u8*)state->planes[0].firstBlock;
        s32 x; s32 hBlocks = state->planes[0].blockWidth; s32 y = state->planes[0].blockHeight;
        for (; y > 0; y--) {
            for (x = hBlocks; x > 0; x--) {
                if (run == 0) {
                    num = decodeHuff(&state->basisNum[0]);
                    if (num == 0) {
                        run = decodeHuff(&state->basisNumRun[0]);
                    }
                    dst[1] = num;
                    dst += 2;
                } else {
                    run--;
                    dst[1] = 0;
                    dst += 2;
                }
            }
            dst += 4;
            
        }
    }
    {
        s32 hBlocks; s32 y; s32 x; u8* u; u8* v;
        u = (u8*)state->planes[1].firstBlock; run = 0; v = (u8*)state->planes[2].firstBlock; hBlocks = state->planes[1].blockWidth; y = state->planes[1].blockHeight;
                for (; y > 0; y--) {
            for (x = hBlocks; x > 0; x--) {
                if (run == 0) {
                    num = decodeHuff(&state->basisNum[1]);
                    if (num == 0) {
                        run = decodeHuff(&state->basisNumRun[1]);
                    }
                    u[1] = num & 0xF;
                    u += 2;
                    v[1] = (num >> 4) & 0xF;
                    v += 2;
                } else {
                    run--;
                    u[1] = 0;
                    u += 2;
                    v[1] = 0;
                    v += 2;
                }
            }
            u += 4;
            v += 4;
        }
    }
}
