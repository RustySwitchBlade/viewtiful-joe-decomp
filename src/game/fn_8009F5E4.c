#include "game.h"
extern u8 lbl_8021CFC8[];

void fn_8009F5E4(void *arg) {
    u8 *e = (u8 *)arg;
    if (e != 0) {
        ((void (*)(void *))*(u32 *)(lbl_8021CFC8 + e[0x9a] * 8))(e);
        if (*(u32 *)(e + 0x8c) & 1) {
            e[0xfa8] = e[0x90];
            e[0xfa9] = e[0x91];
            e[0xfaa] = e[0x92];
            e[0xfab] = e[0x93];
        }
    }
}
