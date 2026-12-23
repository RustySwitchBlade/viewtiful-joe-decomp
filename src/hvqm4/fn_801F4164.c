/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_codec.h"

static inline void setHVQPlaneDesc(Hvqm4VideoContext* seq, u8 idx, u8 hSamp, u8 vSamp) {
    Hvqm4Plane* plane = &seq->work->planes[idx];
    u16 safe;
    u32 offset;
*(s8*)&plane->shiftX = (u32)hSamp == 2;
    plane->width = seq->width >> plane->shiftX;
*(s8*)&plane->shiftY = (u32)vSamp == 2;
    plane->height = seq->height >> plane->shiftY;
    plane->pixelCount = plane->width * plane->height;
    plane->stepX = 2 >> plane->shiftX;
    plane->stepY = 2 >> plane->shiftY;
    plane->stepArea = plane->stepX * plane->stepY;
    plane->blockWidth = seq->width / (hSamp * 4);
    plane->blockHeight = seq->height / (vSamp * 4);
    plane->paddedWidth = plane->blockWidth + 2;
    plane->paddedHeight = plane->blockHeight + 2;
    plane->blockOffsets[0] = 0;
    plane->blockOffsets[3] = 1;
    safe = plane->paddedWidth;
    plane->blockOffsets[1] = safe;
    plane->blockOffsets[2] = safe + 1;
    plane->pixelOffsets[0] = 0;
    plane->pixelOffsets[3] = 4;
    offset = plane->width * 4;
    plane->pixelOffsets[1] = offset;
    plane->pixelOffsets[2] = offset + 4;
}

static inline void setBorder(BlockData* p) {
    p->value = 0x7F;
    p->type = 0xFF;
}

void fn_801F4164(Hvqm4VideoContext* seq, void* buffer) {
    Hvqm4State* state = (Hvqm4State*)buffer;
    u8* next;
    s32 i;
    seq->work = (Hvqm4VideoWork*)state;
    setHVQPlaneDesc(seq, 0, 1, 1);
    setHVQPlaneDesc(seq, 1, seq->samplingX, seq->samplingY);
    setHVQPlaneDesc(seq, 2, seq->samplingX, seq->samplingY);
    if ((state->isLandscape = (u32)seq->width >= (u32)seq->height) != 0) {
        state->hNest = 70;
        state->vNest = 38;
    } else {
        state->hNest = 38;
        state->vNest = 70;
    }
    state->basisNum[0].table = state->basisNum[1].table = (void*)&state->trees[3];
    state->basisNumRun[0].table = state->basisNumRun[1].table = (void*)&state->trees[1];
    state->dcValues[0].table = state->dcValues[1].table = state->dcValues[2].table = (void*)&state->trees[0];
    state->dcRle[0].table = state->dcRle[1].table = state->dcRle[2].table = (void*)&state->trees[1];
    state->bufTree0[0].table = state->bufTree0[1].table = state->bufTree0[2].table = (void*)&state->trees[2];
    state->mvH.table = state->mvV.table = (void*)&state->trees[4];
    state->mcbProc.table = state->mcbType.table = (void*)&state->trees[5];
    next = (u8*)(state + 1);
    for (i = 0; i < 3; i++) {
        Hvqm4Plane* plane = &state->planes[i];
        BlockData* p;
        s32 j;
        plane->blocks = (u16*)next;
        plane->firstBlock = (u16*)(next + plane->paddedWidth * 2 + 2);
        next += plane->paddedWidth * plane->paddedHeight * 2;
        p = (BlockData*)plane->blocks;
        for (j = plane->paddedWidth; j > 0; j--) {
            setBorder(p++);
        }
        p = (BlockData*)next;
        for (j = plane->paddedWidth; j > 0; j--) {
            setBorder(--p);
        }
        p = (BlockData*)plane->blocks + plane->paddedWidth;
        for (j = plane->paddedHeight - 2; j > 0; j--) {
            setBorder(p);
            p += plane->paddedWidth;
        }
        p = (BlockData*)plane->blocks + plane->paddedWidth * 2 - 1;
        for (j = plane->paddedHeight - 2; j > 0; j--) {
            setBorder(p);
            p += plane->paddedWidth;
        }
    }
}
