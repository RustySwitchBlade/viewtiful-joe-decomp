#include "game.h"

void fn_801A9BEC(s32, void *, s32, s32);
extern void *lbl_80338248;

void fn_801A9398(void) {
    (*(u8 *)((u8 *)lbl_80338248 + 0xD1)) = (u8) (*(u8 *)((u8 *)lbl_80338248 + 0xD0));
    (*(u8 *)((u8 *)lbl_80338248 + 0xD7)) = (u8) (*(u8 *)((u8 *)lbl_80338248 + 0xD6));
    (*(u8 *)((u8 *)lbl_80338248 + 0xDD)) = (u8) (*(u8 *)((u8 *)lbl_80338248 + 0xDC));
    if ((s32) (*(u8 *)((u8 *)lbl_80338248 + 0xCE)) == 0) {
        fn_801A9BEC(4, lbl_80338248 + 0x2C, 0x80548000, 0);
    }
}
