#include "game.h"

void PSMTXIdentity(void *);
extern u8 lbl_80225A6C[];

void fn_800F2568(void *arg0) {
    ((void (**)(void *))lbl_80225A6C)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    PSMTXIdentity(arg0 + 0x220);
    (*(f32 *)((u8 *)arg0 + 0x22C)) = (f32) (*(f32 *)((u8 *)arg0 + 0xC));
    (*(f32 *)((u8 *)arg0 + 0x23C)) = (f32) (*(f32 *)((u8 *)arg0 + 0x1C));
    (*(f32 *)((u8 *)arg0 + 0x24C)) = (f32) (*(f32 *)((u8 *)arg0 + 0x2C));
}
