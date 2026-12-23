#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_8011825C(s32 index)
{
    s32 *table = AT(s32 *, lbl_803381B0, 0xA5C);
    return (void *)(table[index] + (u32)table);
}
