#include "game.h"

void fn_8012110C(void *arg0, void *arg1, s32 arg2) {
    register s16 temp_r0 asm("r0");
    register u16 temp_r0_2 asm("r0");

    if (arg2 == 8) {
        temp_r0 = (s8) (*(u8 *)((u8 *)arg1 + 0x1D)) << 8;
        (*(u16 *)((u8 *)arg0 + 0x4C)) = temp_r0;
        (*(u16 *)((u8 *)arg0 + 0x50)) = temp_r0;
    } else {
        temp_r0_2 = (s8) (*(u8 *)((u8 *)arg1 + 0x1E)) << 8;
        (*(u16 *)((u8 *)arg0 + 0x4E)) = temp_r0_2;
        (*(u16 *)((u8 *)arg0 + 0x52)) = temp_r0_2;
    }
    (*(u16 *)((u8 *)arg0 + 0xA)) = (u16) ((*(u16 *)((u8 *)arg0 + 0xA)) | 1);
}
