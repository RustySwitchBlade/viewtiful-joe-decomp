#include "game.h"

void fn_800A011C(s32 id, s32 equal_mode) {
    u8 *entry = (u8 *)*(u32 *)((u8 *)lbl_803381B0 + 0xc78);

    while (entry != 0) {
        if (equal_mode != 0) {
            if (*(u8 *)(entry + 0x94) == id) {
                *(u32 *)(entry + 0x7a8) |= 0x80000000;
            }
        } else if (*(u8 *)(entry + 0x94) != id) {
            *(u32 *)(entry + 0x7a8) |= 0x80000000;
        }
        entry = (u8 *)*(u32 *)(entry + 0x784);
    }
}
