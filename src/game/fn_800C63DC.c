#include "game.h"

void fn_800C49D4();

void fn_800C63DC(void *arg0) {
    fn_800C49D4();
    (*(s32 *)((u8 *)arg0 + 0x10C)) = 0x02000007;
    (*(u16 *)((u8 *)arg0 + 0xD4)) = -1;
    (*(u8 *)((u8 *)arg0 + 0xA4)) = 1;
}
