/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_video.h"
typedef struct BlockData { u8 value; u8 type; } BlockData;
typedef struct StackState {
    u32 planeIdx;
    const BlockData* linePrev;
    const BlockData* lineCurr;
    const BlockData* lineNext;
    BlockData next;
    BlockData curr;
    u8 valuePrev;
} StackState;
void fn_801F09D8(u8* dst, s32 stride, u8 value, u8 top, u8 bottom, u8 left, u8 right);
void fn_801F0B88(void* state, u8* dst, s32 stride, u8 value, u8 type, u32 planeIdx);

static inline void dcBlock(u8* dst, s32 stride, u8 value) {
    dst[0] = dst[1] = dst[2] = dst[3] = value;
    dst += stride;
    dst[0] = dst[1] = dst[2] = dst[3] = value;
    dst += stride;
    dst[0] = dst[1] = dst[2] = dst[3] = value;
    dst += stride;
    dst[0] = dst[1] = dst[2] = dst[3] = value;
}

void fn_801F15D0(void* state, u8* dst, s32 stride, StackState* st) {
    u8 type = st->curr.type;
    if (type == 0) {
        u8 value = st->curr.value;
        u32 top;
        u32 bottom;
        if (st->linePrev->type & 0x77) { top = value; } else { top = st->linePrev->value; }
        if (st->lineNext->type & 0x77) { bottom = value; } else { bottom = st->lineNext->value; }
        { u8 left = st->valuePrev; s32 right = (st->next.type & 0x77) ? value : st->next.value; fn_801F09D8(dst, stride, value, top, bottom, left, right); }
        st->valuePrev = value;
    } else if (type == 8) {
        u8 value = st->curr.value;
        dcBlock(dst, stride, value);
        st->valuePrev = value;
    } else {
        fn_801F0B88(state, dst, stride, st->curr.value, type, st->planeIdx);
        st->valuePrev = st->next.value;
    }
    st->linePrev++;
    st->lineNext++;
}
