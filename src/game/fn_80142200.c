#include "game.h"

extern u8 lbl_8023E700[];

void fn_80142200(void *arg0) {
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x118)) & 0x400) {
        (*(s32 *)((u8 *)arg0 + 0x8C)) = 0;
        return;
    }
    ((void (**)(void *))lbl_8023E700)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
