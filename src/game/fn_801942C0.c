#include "game.h"

extern u8 lbl_8024A560[];

void fn_801942C0(void *arg0) {
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x104)) & 0x40000000) {
        (*(s32 *)((u8 *)arg0 + 0x8C)) = 0;
        return;
    }
    ((void (**)(void *))lbl_8024A560)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
