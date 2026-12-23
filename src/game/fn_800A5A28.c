#include "game.h"

void fn_800A5A28(void *arg0) {
    register u8 temp_r9 asm("r9");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x277)) - 8;
    (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9;
    if (temp_r9 <= 9U) {
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
    }
}
