#include "game.h"

void PSMTXIdentity(void *);
void fn_800A402C(s32);
extern u8 lbl_8021F4C4[];

void fn_800C04C0(void *arg0) {
    ((void (**)(void *))lbl_8021F4C4)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    PSMTXIdentity(arg0 + 0x220);
    (*(f32 *)((u8 *)arg0 + 0x22C)) = (f32) (*(f32 *)((u8 *)arg0 + 0xC));
    (*(f32 *)((u8 *)arg0 + 0x23C)) = (f32) (*(f32 *)((u8 *)arg0 + 0x1C));
    (*(f32 *)((u8 *)arg0 + 0x24C)) = (f32) (*(f32 *)((u8 *)arg0 + 0x2C));
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
        fn_800A402C(arg0);
    }
}
