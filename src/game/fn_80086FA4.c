#include "game.h"
void fn_80086FA4(void* e) {
    u8* p = (u8*)e + 0x5E8;
    if (!*(s16*)(p + 0x102)) return;
    p = *(u8**)(p + 0xC0);
    if (!(*(u32*)((u8*)lbl_803381B0 + 0xAA4) & 0x40000000)) return;
    if (!(*(u32*)(p + 0x38) & 0x40)) return;
    *(f32*)((u8*)e + 0x7EC) = 8.0f;
}
