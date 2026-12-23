#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Block { u8 pad[0x7D6]; u8 flags[0x26]; s8 count; } Block;

s32 fn_80114B28(void)
{
    Block *block = (Block *)lbl_803381B0;
    s32 i;
    for (i = 0; i < block->count; i++) {
        if (block->flags[i] != 0) return 0;
    }
    return 1;
}
