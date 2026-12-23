#include "game.h"

void fn_80193028(GameVec3 *point, GameVec3 *center, GameVec3 *radius, s32 bit) {
    register s32 index asm("r11");
    register u32 *flags asm("r10");
    u32 mask;
    if (!(*(f32 *)((u8 *)point + 4) < *(f32 *)((u8 *)center + 4) + *(f32 *)((u8 *)radius + 4))) return;
    if (!(*(f32 *)((u8 *)point + 4) > *(f32 *)((u8 *)center + 4) - *(f32 *)((u8 *)radius + 4))) return;
    if (!(*(f32 *)((u8 *)point + 8) < *(f32 *)((u8 *)center + 8) + *(f32 *)((u8 *)radius + 8))) return;
    if (!(*(f32 *)((u8 *)point + 8) > *(f32 *)((u8 *)center + 8) - *(f32 *)((u8 *)radius + 8))) return;
    index = bit >> 5;
    index = index << 2;
    mask = 0x80000000u >> ((u32)bit & 31);
    flags = (u32 *)((u8 *)lbl_803381B0 + 0xA90);
    *(u32 *)((u8 *)flags + index) |= mask;
}
