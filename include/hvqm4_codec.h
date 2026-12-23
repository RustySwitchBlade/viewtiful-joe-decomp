/* Part of the reconstructed HVQM4 movie codec. SPDX-License-Identifier: LGPL-2.0-or-later (LICENSES/LGPL-2.0.txt).
 * The codec's names, types and helper functions follow github.com/Tilka/hvqm4, by Tilka and contributors, which is based
 * on the HVQM4 audio decoder by hcs. Changed in 2026 so that it compiles to the bytes in this game. */
#ifndef HVQM4_CODEC_H
#define HVQM4_CODEC_H

#include "hvqm4_video.h"

/* These types and their names follow github.com/Tilka/hvqm4, a reverse-engineered decoder for this library. */
typedef struct BlockData {
    u8 value;
    u8 type;
} BlockData;

typedef struct StackState {
    u32 planeIdx;
    const BlockData* linePrev;
    const BlockData* lineCurr;
    const BlockData* lineNext;
    BlockData next;
    BlockData curr;
    u8 valuePrev;
} StackState;

typedef struct MCPlane {
    s32 rle;
    s32 pbDc;
    BlockData* curBlock;
    BlockData* curRow;
    u8* present;
    u8* top;
    u8* target;
    u8* past;
    u8* future;
    u16 hStride;
    u16 pad26;
    u32 vStride;
    u32 pbPerMcbX;
    u32 stride;
} MCPlane;

typedef struct Fixvl {
    const u8* ptr;
    u32 length;
    u32 bits;
    s32 bitIndex;
} Fixvl;

typedef struct Hvqm4Tree {
    u32 pos;
    s32 root;
    s32 array[2][0x200];
} Hvqm4Tree;

typedef struct BitBuffer {
    const u32* next;
    u32 length;
    u32 bits;
    s32 bitIndex;
} BitBuffer;

/* Same layout as Hvqm4Bitstream. Inlined readers reach the bit fields through &buf, which affects code. */
typedef struct BitBufferWithTree {
    BitBuffer buf;
    Hvqm4Tree* tree;
} BitBufferWithTree;

typedef struct Hvqm4State {
    Hvqm4Plane planes[3];
    Hvqm4HuffmanTable trees[6];
    Hvqm4Bitstream dcValues[3];
    Hvqm4Bitstream dcRle[3];
    Hvqm4Bitstream bufTree0[3];
    Hvqm4Bitstream basisNum[2];
    Hvqm4Bitstream basisNumRun[2];
    Fixvl fixvl[3];
    Hvqm4Bitstream mvH;
    Hvqm4Bitstream mvV;
    Hvqm4Bitstream mcbProc;
    Hvqm4Bitstream mcbType;
    u16 hNest;
    u16 vNest;
    u8 isLandscape;
    u8 nest[70 * 38];
    u8 nestMin[70 * 38];
    u8 nestMax[70 * 38];
    s32 dcMax;
    s32 dcMin;
    u8 unkShift;
    u8 dcShift;
    u8 mcResidualH[2];
    u8 mcResidualV[2];
    u8 pad[2];
} Hvqm4State;

#endif
