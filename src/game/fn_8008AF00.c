#include "game.h"

void fn_800DD9A0(void *, void *);
extern f32 lbl_801FDBE0[];
extern f32 lbl_801FDBE4[];
extern u8 lbl_8021BCC0[];

void fn_8008AF00(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x10100000);
    fn_800DD9A0(arg0, lbl_8021BCC0);
    (*(f32 *)((u8 *)arg0 + 0x9DC)) = (f32) lbl_801FDBE0[0];
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x3E8;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        (*(u8 *)((u8 *)arg0 + 0x91)) = 4;
    }
    (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) lbl_801FDBE4[0];
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
