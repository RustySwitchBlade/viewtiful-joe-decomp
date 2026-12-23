#include "game.h"

extern void *lbl_80338100;

void fn_80008264(s8 arg0, s8 arg1) {
    (*(u8 *)((u8 *)lbl_80338100 + 0x0)) = arg0;
    (*(u8 *)((u8 *)lbl_80338100 + 0x1)) = arg1;
}
