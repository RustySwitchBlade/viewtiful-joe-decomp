#include "game.h"

extern u8 lbl_8021BD68[];

void fn_8008C8BC(void *arg0) {
    if ((*(s32 *)((u8 *)arg0 + 0x174)) & 0x40) {
        (*(u8 *)((u8 *)arg0 + 0x7D0)) = 1;
    }
    ((void (**)(void *))lbl_8021BD68)[(*(u8 *)((u8 *)arg0 + 0x91))](arg0);
}
