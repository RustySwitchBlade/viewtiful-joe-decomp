#ifndef HVQM4_AUDIO_H
#define HVQM4_AUDIO_H

#include "types.h"

/* Observed layout, relative to MovieHandle + 0xC4. Minimum size: 0x24. */
typedef struct Hvqm4AudioState {
    u8* source;
    s16* output;
    s16 predictor;
    u8 reservedA;
    u8 stepIndex;
    u32 reservedC;
    s16* ringBegin;
    s16* ringEnd;
    u8* source2;
    s16* output2;
    s16 predictor2;
    u8 reserved22;
    u8 stepIndex2;
} Hvqm4AudioState;

void fn_801F5128(u8* source, s16* output, s32 format, u32 mode, u32 samples,
                 Hvqm4AudioState* state);

#endif
