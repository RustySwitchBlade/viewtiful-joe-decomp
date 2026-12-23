/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#ifndef HVQM4_HELPERS_H
#define HVQM4_HELPERS_H

#include "hvqm4_codec.h"

/* The small inline helpers in Hudson's source, in forms that have matched. Their shape affects register numbering in
   every function that inlines them, so a draft usually won't match without them. Which helpers there are,
   and their names, follows github.com/Tilka/hvqm4. */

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

static inline void setCode(Hvqm4Bitstream* s, const u8* src) {
    u32 length = *(const u32*)src;
    s->length = length;
    if (length == 0) {
        s->next = 0;
    } else {
        s->next = (const u32*)(src + 4);
    }
    s->bitIndex = -1;
}

static inline void dcBlock(u8* dst, s32 stride, u8 value) {
    dst[0] = dst[1] = dst[2] = dst[3] = value;
    dst += stride;
    dst[0] = dst[1] = dst[2] = dst[3] = value;
    dst += stride;
    dst[0] = dst[1] = dst[2] = dst[3] = value;
    dst += stride;
    dst[0] = dst[1] = dst[2] = dst[3] = value;
}

static inline void OrgBlock(Hvqm4State* state, u8* dst, s32 stride, u32 planeIdx) {
    Fixvl* fix = &state->fixvl[planeIdx];
    const u32* src = (const u32*)fix->ptr;
    u32 w1 = src[1];
    u32 w2 = src[2];
    u32 w3 = src[3];
    *(u32*)dst = src[0];
    dst += stride;
    *(u32*)dst = w1;
    dst += stride;
    *(u32*)dst = w2;
    *(u32*)(dst + stride) = w3;
    fix->ptr = (const u8*)(src + 4);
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

#endif
