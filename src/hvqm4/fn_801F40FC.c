/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_video.h"

u32 fn_801F40FC(Hvqm4VideoContext* c) {
    s32 w = (u32)c->width >> 2; s32 cw = (c->samplingX == 2) ? (w >> 1) : w;
    s32 h = (u32)c->height >> 2; s32 ch = (c->samplingY == 2) ? (h >> 1) : h;
    return (((w + 2) * (h + 2)) + ((cw + 2) * (ch + 2)) * 2) * 2 + 0x81A0;
}
