#include "game.h"

typedef struct Block {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x18 - 0xA];
} Block;

Block *fn_800E2F00(u32 size);

/* Takes a heap block of size bytes, rounded up to 32, and adds flags to its flags. Returns NULL if there is none. */
Block *fn_800E2DF8(s32 flags, u32 size)
{
    Block *block = fn_800E2F00((size + 31) & ~31);

    if (block != NULL) {
        block->flags |= flags;
    }
    return block;
}
