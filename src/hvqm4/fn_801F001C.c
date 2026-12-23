/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_streams.h"

extern s32 lbl_80337368;
extern s32 lbl_8033736C;
s16 fn_801EF968(Hvqm4HuffmanTable* table, Hvqm4Bitstream* stream);

void fn_801F001C(Hvqm4Bitstream* stream, s32 mode, s32 bits) {
    Hvqm4HuffmanTable* table = stream->table;
    lbl_80337368 = mode;
    lbl_8033736C = bits;
    table->nextNode = 0x100;
    if (stream->length != 0) {
        table->root = fn_801EF968(table, stream);
    } else {
        table->root = 0;
    }
}
