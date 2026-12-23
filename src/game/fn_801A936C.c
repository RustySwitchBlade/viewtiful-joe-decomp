#include "game.h"

typedef struct Block { u8 pad0[0xA98]; u32 slots[1]; } Block;

void fn_801A936C(void)
{
    s16 i;
    for (i = 0; i < 1; i++) ((Block *)lbl_803381B0)->slots[i] = 0;
}
