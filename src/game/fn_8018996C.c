#include "game.h"

u32 fn_800D8224(void *object);
extern u8 lbl_802230B8[];

void fn_8018996C(void *object, u32 index) {
    register u32 object_row __asm__("r3") = (u8)fn_800D8224(object);
    register u8 *table __asm__("r9") = lbl_802230B8;
    register u8 *next __asm__("r11") = table + 1;
    register u32 offset __asm__("r30") = index * 2 + object_row * 0x38;
    register u32 one __asm__("r10") = 1;
    u8 second;
    *(volatile u8 *)((u8 *)object + 0x2B4) = table[offset];
    second = next[offset];
    *(volatile u8 *)((u8 *)object + 0x2BF) = one;
    *(volatile u8 *)((u8 *)object + 0x2AC) = second;
}
