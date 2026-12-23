#include "game.h"

extern u8 lbl_8021CFCC[];
void fn_800DD4C4(void *);

void fn_8009FB28(void) {
    u8 *dispatch;
    u8 *entry = (u8 *)*(u32 *)((u8 *)lbl_803381B0 + 4);

    if ((u32)entry < *(u32 *)((u8 *)lbl_803381B0 + 4) +
           *(u32 *)((u8 *)lbl_803381B0 + 0x38) * 0x1270) {
        dispatch = lbl_8021CFCC;
        do {
        if ((*(u32 *)(entry + 0x8c) & 3) == 3) {
            ((void (*)(void *))*(u32 *)(dispatch + entry[0x9a] * 8))(entry);
            fn_800DD4C4(entry);
        }
        entry += 0x1270;
        } while ((u32)entry < *(u32 *)((u8 *)lbl_803381B0 + 4) +
                 *(u32 *)((u8 *)lbl_803381B0 + 0x38) * 0x1270);
    }
}
