/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_video.h"

typedef struct NestState {
    Hvqm4Plane planes[3];
    u8 pad[0x625C - 0xA8];
    u16 hNest;
    u16 vNest;
    u8 landscape;
    u8 data[1];
} NestState;

void fn_801F0520(NestState* state, s32 x, s32 y) {
    u16 vNest;
    u16 hNest;
    s32 hBlocks;
    s32 safe;
    s32 vBlocks;
    u8* row;
    u8* nest2;
    u8* src2;
    s32 vZero;
    s32 hCopy;
    s32 hMirror;
    s32 vMirror;
    s32 hZero;
    s32 i;
    s32 vCopy;
    s32 j;
    u8* src;
    u8* dst;
    safe = state->planes[0].paddedWidth;
    hBlocks = state->planes[0].blockWidth;
    hNest = state->hNest;
    vBlocks = state->planes[0].blockHeight;
    row = (u8*)state->planes[0].firstBlock + (x + y * safe) * 2;
    if (hBlocks < hNest) {
        hCopy = hBlocks;
        hMirror = hNest - hBlocks;
        if (hMirror > hBlocks) {
            hMirror = hBlocks;
        }
        hZero = hNest - (hBlocks + hMirror);
    } else {
        hCopy = hNest;
        hZero = 0;
        hMirror = 0;
    }
    vNest = state->vNest;
    if (vBlocks < vNest) {
        vCopy = vBlocks;
        vMirror = vNest - vBlocks;
        if (vMirror > vBlocks) {
            vMirror = vBlocks;
        }
        vZero = vNest - (vBlocks + vMirror);
    } else {
        vCopy = vNest;
        vZero = 0;
        vMirror = 0;
    }
    dst = state->data;
    for (i = vCopy; i > 0; i--) {
        src = row;
        for (j = hCopy; j > 0; j--) {
            *dst++ = (*src >> 4) & 0xF;
            src += 2;
        }
        for (j = hMirror; j > 0; j--) {
            src -= 2;
            *dst++ = (*src >> 4) & 0xF;
        }
        for (j = hZero; j > 0; j--) {
            *dst++ = 0;
        }
        row += safe * 2;
    }
    nest2 = dst - state->hNest;
    for (i = vMirror; i > 0; i--) {
        src2 = nest2;
        for (j = state->hNest; j > 0; j--) {
            *dst++ = *src2++;
        }
        nest2 -= state->hNest;
    }
    for (i = vZero; i > 0; i--) {
        for (j = state->hNest; j > 0; j--) {
            *dst++ = 0;
        }
    }
}
