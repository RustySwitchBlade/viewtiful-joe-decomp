#include "game.h"

s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8012A260(s32);
void fn_800E3330(s32);
s32 fn_800E2A20(s32);

void fn_8018A220(s32 modeArg, s32 stateArg, s32 valueArg, f32 x, f32 yArg, f32 zArg) {
    register f32 y __asm__("fr30") = yArg;
    register f32 z __asm__("fr31") = zArg;
    register s32 mode __asm__("r31") = modeArg;
    register s32 state __asm__("r29") = stateArg;
    register s32 value __asm__("r30") = valueArg;
    u8 *player;
    u32 entityFlags;
    u32 globalFlags;
    u8 *out;
    player = (u8 *)&lbl_802C6280;
    globalFlags = *(u32 *)(u8 *)&lbl_803381B4;
    entityFlags = *(u32 *)(player + 0x7A8);
    *(u8 *)(player + 0x90) = 6;
    *(u32 *)(u8 *)&lbl_803381B4 = globalFlags | 0x400;
    *(u32 *)(player + 0x7A8) = entityFlags | 0x20;
    *(u32 *)((u8 *)lbl_803381B0 + 0xA80) |= 0x02000000;
    *(u8 *)((u8 *)lbl_803381B0 + 0x1DF3) = fn_800E28FC(1, 0, 0xFF, 0x14, 0);
    fn_8012A260(0);
    while (fn_800E2A20(*(u8 *)((u8 *)lbl_803381B0 + 0x1DF3)) == 0) fn_800E3330(1);
    *(u8 *)((u8 *)lbl_803381B0 + 0xC97) = 1;
    *(u8 *)((u8 *)lbl_803381B0 + 0x158) = mode;
    *(u8 *)((u8 *)lbl_803381B0 + 0x159) = state;
    if (mode != 8) {
        if (value != 0) {
            out = (u8 *)lbl_803381B0;
            *(u8 *)(out + 0x15C) = 1;
            *(f32 *)(out + 0x14C) = x;
            *(f32 *)(out + 0x150) = y;
            __asm__ volatile ("" : : : "memory");
            *(f32 *)(out + 0x154) = z;
        } else *(u8 *)((u8 *)lbl_803381B0 + 0x15C) = value;
    }
}
