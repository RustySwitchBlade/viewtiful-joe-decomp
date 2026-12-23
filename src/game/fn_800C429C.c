#include "game.h"

typedef struct Tables {
    u8 pad0[0x4C308];
    s32 values[0x500];
    u16 slots[1];
} Tables;

s32 fn_800C429C(s32 value, s32 index)
{
    Tables *tables = (Tables *)lbl_803381B0;
    tables->values[tables->slots[index]] = value;
    return 1;
}
