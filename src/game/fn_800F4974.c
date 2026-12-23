#include "game.h"

extern u8 lbl_80225CB0[];

void fn_800F4974(void *arg0) {
    if (arg0 != NULL) {
        ((void (**)(void *))lbl_80225CB0)[(*(u8 *)((u8 *)arg0 + 0x9A))](arg0);
    }
}
