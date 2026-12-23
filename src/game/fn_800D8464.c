#include "game.h"

void fn_800D8464(void *arg0, s32 *arg1) {
    s32 temp_r8;

    temp_r8 = arg1 + 1;
    (*(s32 *)((u8 *)arg0 + 0xF98)) = 0;
    (*(s32 *)((u8 *)arg0 + 0xF94)) = temp_r8;
    (*(s32 *)((u8 *)arg0 + 0xF90)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xF90)) | 0x80000000 | 1);
    (*(s32 *)((u8 *)arg0 + 0xFA0)) = (s32) (*arg1 + temp_r8);
    (*(u8 *)((u8 *)arg0 + 0x2BF)) = 2;
    (*(u8 *)((u8 *)arg0 + 0x2AC)) = 0;
    (*(s32 *)((u8 *)arg0 + 0xF9C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xF9C)) | 0x40000000 | 1);
    (*(s32 *)((u8 *)arg0 + 0xFA4)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x2B5)) = 0;
    __asm__ volatile("" ::: "memory");
    (*(u8 *)((u8 *)arg0 + 0x2AD)) = 0;
    __asm__ volatile("" ::: "memory");
    (*(u8 *)((u8 *)arg0 + 0x2B4)) = 0;
}
