#include "game.h"

void fn_8009F5E4(void *);
void fn_800A3E34(void *, s32, s32, s32, s32, s32);
void fn_800EA618(void *, s32, s32);

void fn_80081738(void *arg0) {
    fn_800A3E34(arg0, 0x7530, 1, 0, 0, 0);
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x128)) & 0x10000000) {
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFBFFFF);
        fn_800EA618(arg0 + 0x250, 0, -3);
        (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
    } else {
        (*(u8 *)((u8 *)arg0 + 0x9A)) = 0x9C;
        fn_8009F5E4(arg0);
    }
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10100000);
}
