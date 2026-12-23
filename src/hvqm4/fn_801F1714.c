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
void fn_801F15D0(void* state, u8* dst, s32 stride, StackState* st);

void fn_801F1714(void* state, u8* dst, s32 stride, StackState* st, s32 hBlocks) {
    s32 i = hBlocks - 1;
    st->next = *st->lineCurr;
    st->valuePrev = st->lineCurr->value;
    while (i > 0) {
        st->curr = st->next;
        st->next = *++st->lineCurr;
        fn_801F15D0(state, dst, stride, st);
        dst += 4;
        i--;
    }
    st->curr = st->next;
    st->lineCurr += 3;
    fn_801F15D0(state, dst, stride, st);
    st->linePrev += 2;
    st->lineNext += 2;
}
