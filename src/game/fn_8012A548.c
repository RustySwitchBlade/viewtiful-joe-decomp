#include "game.h"

typedef struct Slots {
    u8 pad0[0x5243C];
    u16 values[1];
} Slots;
void fn_8012A1C0(s32, s32);

void fn_8012A548(s32 index, s32 value)
{
    if (((Slots *)lbl_803381B0)->values[index] != value) fn_8012A1C0(index, value);
}
