#include "game.h"
void fn_800E2A5C(u32 idx) {
    u8* p = (u8*)lbl_803381B0 + 0x5234C + idx * 0x24;
    if (idx <= 5) *(u16*)(p + 0x18) = 0;
}
