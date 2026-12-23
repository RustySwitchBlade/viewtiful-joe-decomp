#include "game.h"


void fn_8007BBBC(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x10100000);
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = (f32) 1000.0f;
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 0x64;
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = 1;
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0x48) {
        (*(u16 *)((u8 *)arg0 + 0x7F4)) = 1;
        (*(u16 *)((u8 *)arg0 + 0x7F6)) = 0;
    }
}
