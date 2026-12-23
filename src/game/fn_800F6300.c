#include "game.h"

void fn_800F6300(void *arg0) {
    (*(u16 *)((u8 *)arg0 + 0xA2)) = 0;
    (*(f32 *)((u8 *)arg0 + 0xB0)) = (f32) (*(f32 *)((u8 *)arg0 + 0x64));
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
