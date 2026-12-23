#include "game.h"

extern u8 lbl_80221098[];

void fn_800C7F0C(void *arg0) {
    ((void (**)(void *))lbl_80221098)[(*(u8 *)((u8 *)arg0 + 0xA4))](arg0);
}
