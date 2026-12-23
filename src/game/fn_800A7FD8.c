#include "game.h"

void fn_800DD9A0(void *, void *);
void *fn_800AA1F0(void *, s32, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, u8);
extern u8 lbl_8021DF98[];
extern u8 lbl_8021DFD0[];
extern f32 lbl_801FF0EC, lbl_801FF0F0, lbl_801FF0F4;

void fn_800A7FD8(void *arg0) {
    u8 *e = (u8 *)arg0;
    u32 flags = *(u32 *)(e + 0x8c);
    u32 stateFlags = *(u32 *)(e + 0x7a8);
    void *obj;

    *(u32 *)(e + 0x8c) = flags & 0xffff68ff;
    *(u32 *)(e + 0x7a8) = stateFlags | 0x20;
    fn_800DD9A0(arg0, lbl_8021DF98);
    fn_800DD9A0(arg0, lbl_8021DFD0);
    obj = fn_800AA1F0(arg0, 0, 0x2c8, 0, *(s32 *)(e + 0x84), 0);
    if (obj != 0) {
        *(f32 *)((u8 *)obj + 0x98) = 0.5f;
        *(f32 *)((u8 *)obj + 0x40) = 0.0f;
        *(f32 *)((u8 *)obj + 0x44) = 64.0f;
        *(f32 *)((u8 *)obj + 0x48) = 0.0f;
    }
    *(u16 *)(e + 0xfac) = 1;
    *(f32 *)(e + 0xa4) = 0.0f;
    fn_800FE8C0(arg0, 1, e[0x95]);
}
