#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800BBE50(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x20);
    (*(u16 *)((u8 *)arg0 + 0xFAC)) = 1;
    (*(s32 *)((u8 *)arg0 + 0x2C4)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x2C4)) | 0x40000);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        fn_800FE8C0(arg0, 1, 0);
        return;
    }
    fn_800FE8C0(arg0, 1, 2);
}
