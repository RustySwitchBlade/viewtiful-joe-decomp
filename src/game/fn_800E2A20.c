#include "game.h"
int fn_800E2A20(u32 idx) {
    u8* p = (u8*)lbl_803381B0 + 0x5234C + idx * 0x24;
    if (idx <= 5) {
        if (*(u16*)(p + 0x18) & 2) return 1;
        return 0;
    }
    return 1;
}
