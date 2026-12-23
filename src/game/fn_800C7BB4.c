#include "game.h"

extern u8 lbl_80221088[];

void fn_800C7BB4(void *arg0) {
    ((void (**)(void *))lbl_80221088)[(*(u8 *)((u8 *)arg0 + 0xA4))](arg0);
}
