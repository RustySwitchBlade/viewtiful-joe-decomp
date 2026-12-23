#include "game.h"

typedef struct Slots {
    u8 pad0[0x5243C];
    u16 values[1];
} Slots;
void fn_8012A0E4(s32, s32);

s32 fn_8012A4FC(s32 index, s32 value)
{
    if (((Slots *)lbl_803381B0)->values[index] == value) return 0;
    fn_8012A0E4(index, value);
    return 1;
}
