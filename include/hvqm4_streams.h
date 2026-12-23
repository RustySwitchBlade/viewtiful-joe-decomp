/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#ifndef HVQM4_STREAMS_H
#define HVQM4_STREAMS_H

#include "hvqm4_video.h"

#define HVQM4_STREAM(work, offset) ((Hvqm4Bitstream*)((u8*)(work) + (offset)))
#define HVQM4_BIND_STREAM(work, base, offset, slot) do { \
    const u32* chunk = (const u32*)((base) + (offset)); \
    Hvqm4Bitstream* stream = HVQM4_STREAM(work, slot); \
    stream->length = chunk[0]; \
    if (stream->length == 0) { \
        stream->next = 0; \
    } else { \
        stream->next = chunk + 1; \
    } \
    stream->bitIndex = -1; \
} while (0)

void fn_801F001C(Hvqm4Bitstream* stream, s32 mode, s32 bits);
void fn_801F008C(Hvqm4VideoWork* work);
void fn_801F0348(Hvqm4VideoWork* work);
void fn_801F0520(Hvqm4VideoWork* work, s32 x, s32 y);
void fn_801F08C0(Hvqm4VideoWork* work);
void fn_801F17F0(Hvqm4VideoWork* work, s32 plane, u8* output);
void fn_801F38C0(Hvqm4VideoContext* context, u8* output,
                 const u8* reference0, const u8* reference1);

#endif
