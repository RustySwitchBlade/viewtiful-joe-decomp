/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_video.h"

extern u8 lbl_80336928[512];

typedef struct Fix { const u32* ptr; u32 a, b, c; } Fix;
typedef struct State { u8 pad[0x61DC]; Fix fix[3]; } State;

s32 fn_801F12C8(State* state, s32* result, u32 planeIdx);
s32 fn_801F0DB0(State* state, s32* result, u8 numBases, u32 planeIdx);

static inline void OrgBlock(State* state, u8* dst, s32 stride, u32 planeIdx) {
    Fix* fix = &state->fix[planeIdx];
    const u32* src = fix->ptr;
    u32 w1 = src[1]; u32 w2 = src[2]; u32 w3 = src[3];
    *(u32*)dst = src[0]; dst += stride; *(u32*)dst = w1; dst += stride; *(u32*)dst = w2; *(u32*)(dst + stride) = w3;
    fix->ptr = src + 4;
}

void fn_801F0B88(State* state, u8* dst, s32 stride, u8 value, u8 type, u32 planeIdx) {
    type = (u8)type;
    if (type == 6) {
        OrgBlock(state, dst, stride, planeIdx);
    } else {
        s32 result[16];
        u8 shift = *((u8*)state + 0x8198);
        s32 target = (u8)value << shift;
        s32 delta;
        const u8* clip;
        if (type == 1) {
            delta = target - fn_801F12C8(state, result, planeIdx);
        } else {
            delta = target - fn_801F0DB0(state, result, type, planeIdx);
        }
        clip = lbl_80336928 + 128;
        dst[0] = clip[(result[0] + delta) >> shift];
        dst[1] = clip[(result[1] + delta) >> shift];
        dst[2] = clip[(result[2] + delta) >> shift];
        dst[3] = clip[(result[3] + delta) >> shift];
        dst += stride;
        dst[0] = clip[(result[4] + delta) >> shift];
        dst[1] = clip[(result[5] + delta) >> shift];
        dst[2] = clip[(result[6] + delta) >> shift];
        dst[3] = clip[(result[7] + delta) >> shift];
        dst += stride;
        dst[0] = clip[(result[8] + delta) >> shift];
        dst[1] = clip[(result[9] + delta) >> shift];
        dst[2] = clip[(result[10] + delta) >> shift];
        dst[3] = clip[(result[11] + delta) >> shift];
        dst += stride;
        dst[0] = clip[(result[12] + delta) >> shift];
        dst[1] = clip[(result[13] + delta) >> shift];
        dst[2] = clip[(result[14] + delta) >> shift];
        dst[3] = clip[(result[15] + delta) >> shift];
    }
}
