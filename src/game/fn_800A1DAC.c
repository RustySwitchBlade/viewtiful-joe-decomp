#include "game.h"

void *fn_800A1DAC(void *exclude, s32 id) {
    u8 *entry = (u8 *)*(u32 *)((u8 *)lbl_803381B0 + 0xc84);

    while (entry != 0) {
        if (entry != (u8 *)exclude && *(u8 *)(entry + 0x94) == id &&
            (*(u32 *)(entry + 0x8c) & 7) == 7) {
            return entry;
        }
        entry = (u8 *)*(u32 *)(entry + 0x784);
    }
    return 0;
}
