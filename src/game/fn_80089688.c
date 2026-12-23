#include "game.h"

void fn_80089688(void *arg0) {
    register s32 temp_r11 asm("r11");
    register u8 temp_r9 asm("r9");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x277)) - 8;
    temp_r11 = (*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10;
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = temp_r11;
    (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9;
    if (temp_r9 <= 9U) {
        { register s32 next asm("r0"); next = temp_r11 | 0x80000000; (*(s32 *)((u8 *)arg0 + 0x7A8)) = next; }
    }
}
