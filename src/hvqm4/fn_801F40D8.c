/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_video.h"

void fn_801F40D8(Hvqm4VideoContext* context, const Hvqm4VideoInfo* info) {
    context->width = info->width;
    context->height = info->height;
    context->samplingX = info->samplingX;
    context->samplingY = info->samplingY;
}
