#include "game.h"

void fn_800DDA94(void *, void *, s32);
extern u8 lbl_80226244[];

void fn_800F7CF8(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10000 | 0x8040) & 0xFFFFFFFB);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        fn_800DDA94(arg0, lbl_80226244, 1);
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
