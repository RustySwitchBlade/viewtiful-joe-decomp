#include "game.h"

/* A loaded data block whose header holds seven offsets from its own start. */
typedef struct Block {
    u32 offset0;
    u32 unk4;
    u32 unk8;
    u32 offsetC;
    u32 offset10;
    u32 offset14;
    u32 unk18;
    u32 offset1C;
    u8 pad20[0x30 - 0x20];
    u32 offset30;
    u32 offset34;
} Block;

/* Turns the block's offsets into addresses, once: a field that is already an address is
   negative as a signed number. */
void fn_801A4B78(Block *block)
{
    if ((s32)block->offsetC < 0) return;
    block->offsetC += (u32)block;
    block->offset10 += (u32)block;
    block->offset0 += (u32)block;
    block->offset14 += (u32)block;
    block->offset1C += (u32)block;
    block->offset30 += (u32)block;
    block->offset34 += (u32)block;
}
