#include "game.h"

void fn_800F125C(void *arg0) {
    register s16 var_r9 asm("r9");
    register s8 var_r0 asm("r0");

    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    (*(s32 *)((u8 *)arg0 + 0x178)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x178)) | 1);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        var_r0 = 0x40;
        var_r9 = 0x412;
    } else {
        var_r0 = 0x60;
        var_r9 = 0x413;
    }
    (*(u8 *)((u8 *)arg0 + 0x277)) = var_r0;
    (*(u16 *)((u8 *)arg0 + 0x2C8)) = var_r9;
    __asm__ volatile("" ::: "memory");
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
