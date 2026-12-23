#include "dolphin/types.h"

/* The one function of the SDK's texture palette library that this game links (0x801EEEB0). The name and the
 * types are inferred: the code returns the address of entry `id` in an array of 8-byte entries whose pointer is
 * at offset 8, which is TEXGet on a TEXPalette, and the game calls it on the texture files it loads
 * (src/game/fn_801A5484.c, fn_801A8E04.c). The rest of the library is not in the DOL. */

typedef struct {
    void* textureHeader;
    void* CLUTHeader;
} TEXDescriptor, *TEXDescriptorPtr;

typedef struct {
    u32 versionNumber;
    u32 numDescriptors;
    TEXDescriptorPtr descriptorArray;
} TEXPalette, *TEXPalettePtr;

TEXDescriptorPtr TEXGet(TEXPalettePtr pal, u32 id) {
    return &pal->descriptorArray[id];
}
