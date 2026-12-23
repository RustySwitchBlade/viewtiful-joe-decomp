/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_helpers.h"

void fn_801F09D8(u8* dst, s32 stride, u8 value, u8 top, u8 bottom, u8 left, u8 right);
void fn_801F0B88(Hvqm4State* state, u8* dst, s32 stride, u8 value, u8 type, s32 planeIdx);

void fn_801F3148(Hvqm4State* state, MCPlane* mc) {
    s32 i;
    MCPlane* m;
    Hvqm4Plane* plane;
    BlockData* blocks;
    u32 safe;
    u16* mcb;
    u32* pb;
    s32 count;
    s32 j;
    u32 stride;
    u8 value;
    u8 type;
    s32 top;
    s32 left;
    s32 right;
    s32 bottom;
    m = mc; plane = state->planes;
    for (i = 0; i < 3; i++, m++, plane++) {
        blocks = m->curBlock;
        mcb = plane->blockOffsets;
        safe = plane->paddedWidth;
        pb = plane->pixelOffsets;
        count = plane->stepArea;
        j = 0;
        stride = plane->width;
        for (; j < count; j++) {
            u32 off = *mcb++;
            u8* dst = m->top + *pb++;
            BlockData* b = &blocks[off];
            value = b->value;
            type = b->type & 0xF;
            if (type == 0) {
                if (blocks[off - safe].type & 0x77) { top = value; } else { top = blocks[off - safe].value; }
                if (b[-1].type & 0x77) { left = value; } else { left = b[-1].value; }
                if (b[1].type & 0x77) { right = value; } else { right = b[1].value; }
                if (blocks[off + safe].type & 0x77) { bottom = value; } else { bottom = blocks[off + safe].value; }
                fn_801F09D8(dst, stride, value, top, bottom, left, right);
            } else if (type == 8) {
                dcBlock(dst, stride, value);
            } else {
                fn_801F0B88(state, dst, stride, value, type, i);
            }
        }
    }
}
