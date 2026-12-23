/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_helpers.h"

void fn_801F20A8(Hvqm4State* state, u8* dst, u8* src, s32 stride, u8 type, u8* nest, s32 hNest, u32 planeIdx, s32 hx, s32 hy);

static inline void OrgBlock2(Hvqm4State* state, u8* dst, s32 stride, u32 i) {
    const u32* src = (const u32*)state->fixvl[i].ptr;
    u32 w1 = src[1];
    u32 w2 = src[2];
    u32 w3 = src[3];
    *(u32*)dst = src[0];
    dst += stride;
    *(u32*)dst = w1;
    dst += stride;
    *(u32*)dst = w2;
    *(u32*)(dst + stride) = w3;
    state->fixvl[i].ptr = (const u8*)(src + 4);
}

void fn_801F2F40(Hvqm4State* state, MCPlane* mc, s32 x, s32 y) {

    Hvqm4Plane* plane;
    MCPlane* m;
    s32 i;
    s32 j;
    u8* nest;
    s32 hx;
    s32 hy;
    u8* src;
    u16* mcb;
    u32* offsets;
    s32 count;
    s32 px;
    s32 py;
    if (state->isLandscape != 0) {
        px = (s32)mc->target;
        py = (x >> 1) + px;
        px = ((y >> 1) - 16) * state->planes[0].width;
        nest = (u8*)(py + px);
        nest -= 32;
    } else {
        px = (s32)mc->target;
        py = (x >> 1) + px;
        px = ((y >> 1) - 32) * state->planes[0].width;
        nest = (u8*)(py + px);
        nest -= 16;
    }
    for (i = 0; i < 3; i++) {
        m = &mc[i]; plane = &state->planes[i];
        px = x >> plane->shiftX;
        py = y >> plane->shiftY;
        hx = px & 1;
        hy = py & 1;
        mcb = plane->blockOffsets; offsets = plane->pixelOffsets; count = plane->stepArea; src = m->target + ((py >> 1) * plane->width + (px >> 1));
         for (j = 0; j < count; j++) {
            u16 off = *mcb++;
            u32 pb = *offsets++;
            u8 type = m->curBlock[off].type & 0xF;
            u8* dst = m->top + pb;
            if (type == 6) {
                { const u32* w; u32 w3; u32 w2; u32 w1; u8* d2; u32 s; s = plane->width; w = (const u32*)state->fixvl[i].ptr; w1 = w[1]; w2 = w[2]; w3 = w[3]; d2 = dst + s; *(u32*)dst = w[0]; *(u32*)d2 = w1; d2 += s; *(u32*)d2 = w2; *(u32*)(d2 + s) = w3; state->fixvl[i].ptr = (const u8*)(w + 4); }
            } else {
                u8* from = src + pb;
                if (type == 0) {
                    _MotionComp(dst, plane->width, from, plane->width, hx, hy);
                } else {
                    fn_801F20A8(state, dst, from, plane->width, type, nest, state->planes[0].width, i, hx, hy);
                }
            }
        }
    }
}
