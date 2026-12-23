/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_video.h"

typedef struct Nest {
    u8 pad0[0x625C];
    u16 hSize;
    u16 vSize;
    u8 pad[1];
    u8 data[0xA64];
    u8 minData[0xA64];
    u8 maxData[0xA64];
} Nest;

void fn_801F08C0(Nest* state) {
    {
        u32 x;
        u32 y;
        u8* src;
        u8* hi;
        u8* lo;
        src = state->data;
        hi = state->maxData;
        lo = state->minData;
        for (y = 0; y < state->vSize; y++) {
            for (x = 0; x < state->hSize - 2; x++) {
                u8 a = src[0];
                u8 b = src[2];
                if (a > b) {
                    *hi++ = a;
                    *lo++ = b;
                } else {
                    *hi++ = b;
                    *lo++ = a;
                }
                src++;
            }
            src += 2;
            hi += 2;
            lo += 2;
        }
    }
    {
        u8 b;
        u8* hi;
        u8* lo;
        u32 y;
        u32 x;
        s32 skip;
        u8 h;
        u8 l;
        u8 a;
        hi = state->maxData;
        lo = state->minData;
        skip = state->hSize * 2;
        for (y = 0; y < state->vSize - 2; y++) {
            for (x = 0; x < state->hSize - 2; x++) {
                h = hi[skip];
                a = *hi;
                b = *lo;
                l = lo[skip];
                if (a <= h) {
                    *hi = h;
                }
                if (b >= l) {
                    *lo = l;
                }
                hi++;
                lo++;
            }
            hi += 2;
            lo += 2;
        }
    }
}
