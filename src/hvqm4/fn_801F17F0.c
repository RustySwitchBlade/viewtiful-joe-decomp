/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_codec.h"

void fn_801F1714(void* state, u8* dst, s32 stride, StackState* st, s32 hBlocks);

void fn_801F17F0(Hvqm4VideoWork* state, s32 planeIdx, u8* dst) {
    StackState st; u32 stride; u16 hBlocks; s32 skip; s32 vBlocks; u32 pad;
    stride = state->planes[planeIdx].width;
    hBlocks = state->planes[planeIdx].blockWidth;
    skip = (u32)state->planes[planeIdx].width << 2;
    vBlocks = state->planes[planeIdx].blockHeight;
    pad = state->planes[planeIdx].paddedWidth;
    st.planeIdx = planeIdx;
    st.linePrev = (BlockData*)state->planes[planeIdx].firstBlock;
    st.lineCurr = (BlockData*)state->planes[planeIdx].firstBlock;
    st.lineNext = (BlockData*)(state->planes[planeIdx].firstBlock + pad);
    if (vBlocks > 0) {
        fn_801F1714(state, dst, stride, &st, hBlocks);
        dst += skip;
        vBlocks--;
    }
    st.linePrev = (BlockData*)state->planes[planeIdx].firstBlock;
    while (vBlocks > 1) {
        fn_801F1714(state, dst, stride, &st, hBlocks);
        dst += skip;
        vBlocks--;
    }
    if (vBlocks > 0) {
        st.lineNext = st.lineCurr;
        fn_801F1714(state, dst, stride, &st, hBlocks);
    }
}
