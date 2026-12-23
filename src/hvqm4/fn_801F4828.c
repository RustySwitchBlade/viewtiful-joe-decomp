/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_codec.h"

void fn_801F001C(Hvqm4Bitstream* stream, s32 mode, s32 bits);
void fn_801F008C(Hvqm4State* state);
void fn_801F0348(Hvqm4State* state);
void fn_801F0520(Hvqm4State* state, u16 x, u16 y);
void fn_801F08C0(Hvqm4State* state);
void fn_801F17F0(Hvqm4State* state, s32 planeIdx, u8* dst);

static inline void setCode(Hvqm4Bitstream* s, const u8* src) {
    u32 length = *(const u32*)src;
    s->length = length;
    if (length == 0) {
        s->next = 0;
    } else {
        s->next = (const u32*)(src + 4);
    }
    s->bitIndex = -1;
}

void fn_801F4828(Hvqm4VideoContext* context, const Hvqm4IntraPacket* packet, u8* output) {
    Hvqm4State* state = (Hvqm4State*)context->work;
    const u8* base = (const u8*)packet + 0x48;
    s32 i;

    state->unkShift = packet->flags;
    setCode(&state->basisNum[0], base + packet->offsets[0]);
    setCode(&state->basisNumRun[0], base + packet->offsets[1]);
    setCode(&state->basisNum[1], base + packet->offsets[2]);
    setCode(&state->basisNumRun[1], base + packet->offsets[3]);
    setCode(&state->dcValues[0], base + packet->offsets[4]);
    setCode(&state->bufTree0[0], base + packet->offsets[5]);
    setCode((Hvqm4Bitstream*)&state->fixvl[0], base + packet->offsets[6]);
    setCode(&state->dcValues[1], base + packet->offsets[7]);
    setCode(&state->bufTree0[1], base + packet->offsets[8]);
    setCode((Hvqm4Bitstream*)&state->fixvl[1], base + packet->offsets[9]);
    setCode(&state->dcValues[2], base + packet->offsets[10]);
    setCode(&state->bufTree0[2], base + packet->offsets[11]);
    setCode((Hvqm4Bitstream*)&state->fixvl[2], base + packet->offsets[12]);
    setCode(&state->dcRle[0], base + packet->offsets[13]);
    setCode(&state->dcRle[1], base + packet->offsets[14]);
    setCode(&state->dcRle[2], base + packet->offsets[15]);

    fn_801F001C(&state->basisNum[0], 0, 0);
    fn_801F001C(&state->basisNumRun[0], 0, 0);
    fn_801F001C(&state->dcValues[0], 1, packet->scale);
    fn_801F001C(&state->bufTree0[0], 0, 2);
    state->dcMax = 0x7F << packet->scale;
    state->dcMin = -0x80 << packet->scale;
    fn_801F008C(state);
    fn_801F0348(state);
    fn_801F0520(state, packet->windowX, packet->windowY);
    fn_801F08C0(state);
    for (i = 0; i < 3; i++) {
        fn_801F17F0(state, i, output);
        output += state->planes[i].pixelCount;
    }
}
