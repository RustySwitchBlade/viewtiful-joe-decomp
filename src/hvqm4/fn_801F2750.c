/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_video.h"

u32 fn_801F29C8(Hvqm4VideoWork* state, u8* basis, s32* sum, u8* nest, s32 stride, u32 planeIdx);

s32 fn_801F2750(Hvqm4VideoWork* state, s32* result, u8 numBases, u8* nest, s32 stride, u32 planeIdx) {
    s32 temp = 0;
    u8 basis[16];
    result[0] = result[1] = result[2] = result[3] = result[4] = result[5] = result[6] = result[7] = result[8] = result[9] =
        result[10] = result[11] = result[12] = result[13] = result[14] = result[15] = 0;
    while (numBases--) {
        u32 factor = fn_801F29C8(state, basis, &temp, nest, stride, planeIdx);
        result[0] += factor * basis[0];
        result[1] += factor * basis[1];
        result[2] += factor * basis[2];
        result[3] += factor * basis[3];
        result[4] += factor * basis[4];
        result[5] += factor * basis[5];
        result[6] += factor * basis[6];
        result[7] += factor * basis[7];
        result[8] += factor * basis[8];
        result[9] += factor * basis[9];
        result[10] += factor * basis[10];
        result[11] += factor * basis[11];
        result[12] += factor * basis[12];
        result[13] += factor * basis[13];
        result[14] += factor * basis[14];
        result[15] += factor * basis[15];
    }
    return (result[0] + result[1] + result[2] + result[3] + result[4] + result[5] + result[6] + result[7] + result[8] +
            result[9] + result[10] + result[11] + result[12] + result[13] + result[14] + result[15]) >> 4;
}
