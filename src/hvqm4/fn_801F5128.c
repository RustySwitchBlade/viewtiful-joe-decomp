/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#include "hvqm4_audio.h"

extern s32 lbl_80256EA0[89][8];
extern u8 lbl_802579C0[89][8];

void fn_801F5128(u8* source, s16* output, s32 format, u32 mode, u32 samples,
                 Hvqm4AudioState* state) {
    s16* begin;
    s16* end;
    s32 predictor;
    u32 code;
    u32 code2;
    u32 index;
    s32 predictor2;
    u32 index2;
    u32 packed;
    u8 b;

    if (source != NULL) {
        begin = state->ringBegin;
        end = state->ringEnd;
        if (format == 2) {
            if (mode == 1) {
                b = source[1];
                state->predictor = (source[0] << 8) | (b & 0x80);
                state->stepIndex = b & 0x7F;
                b = source[3];
                state->predictor2 = (source[2] << 8) | (b & 0x80);
                state->stepIndex2 = b & 0x7F;
                source += 4;
                output[1] = state->predictor;
                output[0] = state->predictor2;
                output += 2;
                if (output >= end) {
                    output = begin;
                }
                --samples;
            } else if (mode == 3) {
                state->predictor = (source[0] << 8) | source[1];
                state->stepIndex = source[2];
                state->predictor2 = (source[3] << 8) | source[4];
                state->stepIndex2 = source[5];
                source += 6;
                output[1] = state->predictor;
                output[0] = state->predictor2;
                output += 2;
                if (output >= end) {
                    output = begin;
                }
                --samples;
            }
            predictor = state->predictor;
            index = state->stepIndex;
            predictor2 = state->predictor2;
            index2 = state->stepIndex2;
            while (samples != 0) {
                packed = *source++;
                code = (packed >> 4) & 7;
                if ((packed & 0x80) == 0) {
                    predictor += lbl_80256EA0[index][code];
                    if (predictor > 32767) {
                        predictor = 32767;
                    }
                } else {
                    predictor -= lbl_80256EA0[index][code];
                    if (predictor < -32768) {
                        predictor = -32768;
                    }
                }
                index = lbl_802579C0[index][code];
                code2 = packed & 7;
                if ((packed & 8) == 0) {
                    predictor2 += lbl_80256EA0[index2][code2];
                    if (predictor2 > 32767) {
                        predictor2 = 32767;
                    }
                } else {
                    predictor2 -= lbl_80256EA0[index2][code2];
                    if (predictor2 < -32768) {
                        predictor2 = -32768;
                    }
                }
                index2 = lbl_802579C0[index2][code2];
                output[1] = predictor;
                output[0] = predictor2;
                output += 2;
                if (output >= end) {
                    output = begin;
                }
                --samples;
            }
            state->predictor = predictor;
            state->stepIndex = index;
            state->predictor2 = predictor2;
            state->stepIndex2 = index2;
            state->source = source;
            state->source2 = source;
            state->output = output;
            state->output2 = output;
        } else {
            if (mode == 1) {
                b = source[1];
                state->predictor = (source[0] << 8) | (b & 0x80);
                state->stepIndex = b & 0x7F;
                source += 2;
                output[0] = output[1] = state->predictor;
                output += 2;
                if (output >= end) {
                    output = begin;
                }
                --samples;
            } else if (mode == 3) {
                state->predictor = (source[0] << 8) | source[1];
                state->stepIndex = source[2];
                source += 3;
                output[0] = output[1] = state->predictor;
                output += 2;
                if (output >= end) {
                    output = begin;
                }
                --samples;
            }
            predictor = state->predictor;
            index = state->stepIndex;
            { u8 pm; u32 cm; u32 c2;
            while (samples != 0) {
                pm = *source++;
                cm = (pm >> 4) & 7;
                if ((pm & 0x80) == 0) {
                    predictor += lbl_80256EA0[index][cm];
                    if (predictor > 32767) {
                        predictor = 32767;
                    }
                } else {
                    predictor -= lbl_80256EA0[index][cm];
                    if (predictor < -32768) {
                        predictor = -32768;
                    }
                }
                index = lbl_802579C0[index][cm];
                output[0] = output[1] = predictor;
                output += 2;
                if (output >= end) {
                    output = begin;
                }
                if (samples == 1) {
                    break;
                }
                c2 = pm & 7;
                if ((pm & 8) == 0) {
                    predictor += lbl_80256EA0[index][c2];
                    if (predictor > 32767) {
                        predictor = 32767;
                    }
                } else {
                    predictor -= lbl_80256EA0[index][c2];
                    if (predictor < -32768) {
                        predictor = -32768;
                    }
                }
                index = lbl_802579C0[index][c2];
                output[0] = output[1] = predictor;
                output += 2;
                if (output >= end) {
                    output = begin;
                }
                samples -= 2;
            }
            }
            state->predictor = predictor;
            state->stepIndex = index;
            state->source = source;
            state->output = output;
        }
    }
}
