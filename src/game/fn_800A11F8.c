#include "game.h"
void fn_800A0DB0(void* vec, int n, int flag, f32 value);
void fn_800A11F8(void* e) {
    int n;
    if (*(u32*)((u8*)lbl_803381B0 + 0xA70) & 0x08000000) return;
    n = *(u8*)((u8*)e + 0x1265);
    if (!n) return;
    fn_800A0DB0((u8*)e + 0x60, n, 1, *(f32*)((u8*)e + 0x70));
}
