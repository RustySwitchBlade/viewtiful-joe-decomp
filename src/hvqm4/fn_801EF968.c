/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_codec.h"

extern s32 lbl_80337368;
extern s32 lbl_8033736C;

static inline s32 fn_801EFFDC(BitBuffer* s) {
    s32 bit = s->bitIndex;
    u32 word;
    u32 value;
    if (bit < 0) {
        word = *s->next++;
        s->bits = word;
        bit = 31;
    } else {
        word = s->bits;
    }
    value = (word >> bit) & 1;
    word = bit - 1;
    s->bitIndex = word;
    return value;
}

static inline s16 fn_801EFF7C(BitBuffer* s) {
    u32 value;
    s32 bit = s->bitIndex;
    if (bit >= 7) {
        value = s->bits;
        value >>= bit - 7;
        bit -= 8;
    } else {
        value = s->bits;
        value <<= 7 - bit;
        s->bits = *s->next++;
        value |= s->bits >> (bit + 25);
        bit += 24;
    }
    s->bitIndex = bit;
    return value & 0xFF;
}

s16 fn_801EF968(Hvqm4Tree* tree, BitBuffer* s) {
    if (fn_801EFFDC(s)) {
        u32 pos = tree->pos++;
        tree->array[0][pos] = fn_801EF968(tree, s);
        tree->array[1][pos] = fn_801EF968(tree, s);
        return pos;
    } else {
        s16 byte = fn_801EFF7C(s);
        s16 symbol = byte;
        if (lbl_80337368 != 0 && symbol > 127) {
            symbol -= 256;
        }
        tree->array[0][byte] = (s16)(symbol << lbl_8033736C);
        return byte;
    }
}
