/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_helpers.h"

void fn_801F1CB4(Hvqm4State* state, MCPlane* mc, s32 proc, s32 type) {
    u8 blockType = (type << 5) | (proc << 4);
    if (proc == 1) {
        Hvqm4Plane* plane;
        BlockData* blocks;
        u16* mcb;
        s32 i;
        s32 j;
        plane = state->planes;
        for (i = 0; i < 3; i++) {
            s32 n;
            n = plane->stepArea;
            mcb = plane->blockOffsets;
            blocks = mc->curBlock;
            for (j = 0; j < n; j++) {
                blocks[*mcb++].type = blockType;
            }
            mc++;
            plane++;
        }
    } else {
        s32 j;
        u16* mcb = state->planes[0].blockOffsets;
        BlockData* y = mc[0].curBlock;
        for (j = state->planes[0].stepArea; j > 0; j--) {
            u32 off = *mcb++;
            if (mc[0].rle == 0) {
                s16 h = decodeHuff(&state->basisNum[0]);
                if (h == 0) {
                    y[off].type = blockType;
                    mc[0].rle = decodeHuff(&state->basisNumRun[0]);
                } else {
                    y[off].type = blockType | h;
                }
            } else {
                y[off].type = blockType;
                mc[0].rle--;
            }
        }
        {
            BlockData* u = mc[1].curBlock;
            BlockData* v = mc[2].curBlock;
            mcb = state->planes[1].blockOffsets;
            for (j = state->planes[1].stepArea; j > 0; j--) {
                u32 off = *mcb++;
                if (mc[1].rle == 0) {
                    s16 h = decodeHuff(&state->basisNum[1]);
                    if (h == 0) {
                        u[off].type = blockType;
                        v[off].type = blockType;
                        mc[1].rle = decodeHuff(&state->basisNumRun[1]);
                    } else {
                        u[off].type = blockType | (h & 0xF);
                        v[off].type = blockType | ((h >> 4) & 0xF);
                    }
                } else {
                    u[off].type = blockType;
                    v[off].type = blockType;
                    mc[1].rle--;
                }
            }
        }
    }
}
