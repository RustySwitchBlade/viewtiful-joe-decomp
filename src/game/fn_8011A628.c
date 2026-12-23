#include "game.h"

extern void *lbl_8033822C;

void fn_8011A628(s8 arg0, s8 arg1) {
    (*(u8 *)((u8 *)lbl_8033822C + 0x0)) = arg0;
    (*(u8 *)((u8 *)lbl_8033822C + 0x1)) = arg1;
}
