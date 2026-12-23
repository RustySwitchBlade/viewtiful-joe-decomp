#include "game.h"

void fn_8019CF9C(s32);
extern u8 lbl_802441AC[];

void fn_80163728(void *arg0) {
    ((void (**)(void *))lbl_802441AC)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x128)) & 0x8000) {
        fn_8019CF9C(arg0);
    }
}
