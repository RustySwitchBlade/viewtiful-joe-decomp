#include "game.h"

void fn_800EC8E8(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0xAC)) = (f32) (*(f32 *)((u8 *)arg0 + 0x70));
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
