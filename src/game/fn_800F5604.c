#include "game.h"

void fn_8019C7CC(s32);
extern u8 lbl_802260D0[];

void fn_800F5604(void *arg0) {
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        ((void (**)(void *))lbl_802260D0)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
        if ((s32) (*(s32 *)((u8 *)arg0 + 0x7A8)) < 0) {
            fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x808)));
            fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x80C)));
            fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x810)));
            fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x814)));
            fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x818)));
            fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x81C)));
            fn_8019C7CC((*(s32 *)((u8 *)arg0 + 0x820)));
            fn_8019C7CC(arg0);
        }
    }
}
