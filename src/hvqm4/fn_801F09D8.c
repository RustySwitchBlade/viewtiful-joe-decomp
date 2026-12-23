/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "types.h"

extern u8 lbl_80336928[512];

void fn_801F09D8(u8* dst, s32 stride, u8 value, u8 top, u8 bottom, u8 left, u8 right) {
    s32 tmb;
    s32 lmr;
    s32 vph;
    s32 vmh;
    s32 v2;
    s32 v8;
    s32 tpl;
    s32 tpr;
    s32 bpr;
    s32 bpl;
    s32 tml;
    s32 tmr;
    s32 bmr;
    s32 bml;
    tmb = top - bottom;
    lmr = left - right;
    vph = tmb + lmr;
    vmh = tmb - lmr;
    v2 = value << 1;
    v8 = (value << 3) + 4;
    tpl = (top + left) - v2;
    tpr = (top + right) - v2;
    bpr = (bottom + right) - v2;
    bpl = (left + bottom) - v2;
    tml = top - left;
    tmr = top - right;
    bmr = bottom - right;
    bml = bottom - left;
    dst[0] = (lbl_80336928 + 128)[((v8 + vph) + tpl) >> 3];
    dst[1] = (lbl_80336928 + 128)[((v8 + vph) + tml) >> 3];
    dst[2] = (lbl_80336928 + 128)[((v8 + vmh) + tmr) >> 3];
    dst[3] = (lbl_80336928 + 128)[((v8 + vmh) + tpr) >> 3];
    dst += stride;
    dst[0] = (lbl_80336928 + 128)[((v8 + vph) - tml) >> 3];
    dst[1] = (lbl_80336928 + 128)[(v8 - bpr) >> 3];
    dst[2] = (lbl_80336928 + 128)[(v8 - bpl) >> 3];
    dst[3] = (lbl_80336928 + 128)[((v8 + vmh) - tmr) >> 3];
    dst += stride;
    dst[0] = (lbl_80336928 + 128)[((v8 - vmh) - bml) >> 3];
    dst[1] = (lbl_80336928 + 128)[(v8 - tpr) >> 3];
    dst[2] = (lbl_80336928 + 128)[(v8 - tpl) >> 3];
    dst[3] = (lbl_80336928 + 128)[((v8 - vph) - bmr) >> 3];
    dst += stride;
    dst[0] = (lbl_80336928 + 128)[((v8 - vmh) + bpl) >> 3];
    dst[1] = (lbl_80336928 + 128)[((v8 - vmh) + bml) >> 3];
    dst[2] = (lbl_80336928 + 128)[((v8 - vph) + bmr) >> 3];
    dst[3] = (lbl_80336928 + 128)[((v8 - vph) + bpr) >> 3];
}
