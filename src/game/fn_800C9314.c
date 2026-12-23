#include "game.h"

extern u8 lbl_802210D4[];

void fn_800C9314(void *arg0) {
    ((void (**)(void *))lbl_802210D4)[(*(u8 *)((u8 *)arg0 + 0xA4))](arg0);
}
