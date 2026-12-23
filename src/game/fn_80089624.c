#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_80089624(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x274)) = 0xFF;
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
    (*(u8 *)((u8 *)arg0 + 0x275)) = 0x80;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    (*(u8 *)((u8 *)arg0 + 0x276)) = 0x80;
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0xFF;
    fn_800FE8C0(arg0, 1, 3);
}
