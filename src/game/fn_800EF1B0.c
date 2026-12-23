#include "game.h"

void fn_800EF1B0(void *arg0) {
    register u8 temp_r9 asm("r9");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x91));
    if ((s32) temp_r9 == 0) {
        (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) (temp_r9 + 1);
        (*(u8 *)((u8 *)arg0 + 0x277)) = 0x80;
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    }
}
