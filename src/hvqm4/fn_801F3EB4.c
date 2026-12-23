/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "types.h"

/* HVQM4InitDecoder: builds the codec's clip, motion-compensation divisor and reciprocal tables.
 * Defining the tables here (in clamp, mcDiv, divTable order) makes CodeWarrior reach all three from one
 * base, as the original does. Loop 2 only gets the original register numbering as an inline helper. */
u8 lbl_80336928[512];
s32 lbl_80336B28[16];
s32 lbl_80336B68[512];

static inline void initMcDiv(void) {
    s32 j;
    lbl_80336B28[0] = 0;
    for (j = 1; j < 16; j++) {
        lbl_80336B28[j] = (4096 / (j * 16)) << 4;
    }
}

void fn_801F3EB4(void) {
    s32 x;
    s32 i;
    u8* p;
    s32 j;
    for (i = 0, x = -128, p = lbl_80336928; i < 512; i++, x++) {
        *p++ = x < 0 ? 0 : (x > 255 ? 255 : (u8)x);
    }
    initMcDiv();
    lbl_80336B68[0] = 0;
    for (j = 1; j < 512; j++) {
        lbl_80336B68[j] = 4096 / j;
    }
}
