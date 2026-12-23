#include "game.h"

void fn_8009FC30(s32 id, u32 mask, s32 set) {
    u8 *entry = (u8 *)*(u32 *)((u8 *)lbl_803381B0 + 0xc78);

    while (entry != 0) {
        if (*(u8 *)(entry + 0x94) == id) {
            if (set != 0) {
                *(u32 *)(entry + 0x8c) |= mask;
            } else {
                *(u32 *)(entry + 0x8c) &= ~mask;
            }
        }
        entry = (u8 *)*(u32 *)(entry + 0x784);
    }
}
