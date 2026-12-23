#include "game.h"
extern const f32 lbl_801FBBF8[16];
extern const f32 lbl_801FBBFC[16];
void fn_8006AB20(void* e) {
    *(f32*)((u8*)e + 0x7EC) = lbl_803381B0->value52484 * lbl_801FBBF8[0];
    if (*(u8*)((u8*)e + 0x92) != 0) return;
    *(u8*)((u8*)e + 0x92) = *(u8*)((u8*)e + 0x92) + 1;
    *(f32*)((u8*)e + 0xA4) = lbl_801FBBFC[0];
}
