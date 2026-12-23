#include "game.h"

typedef struct Slots {
    u8 pad0[0x5243C];
    u16 values[1];
} Slots;
s32 fn_8012A200(s32, s32);

s32 fn_8012A584(s32 index, s32 value)
{
    if (((Slots *)lbl_803381B0)->values[index] == value) return 1;
    return (s16)fn_8012A200(index, value);
}
