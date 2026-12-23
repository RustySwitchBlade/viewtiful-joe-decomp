#include "game.h"

extern u8 lbl_8023D654[];

void fn_80134A98(void *arg0) {
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x114)) & 0x2000) {
        (*(u8 *)((u8 *)arg0 + 0x90)) = 2U;
    }
    ((void (**)(void *))lbl_8023D654)[(*(u8 *)((u8 *)arg0 + 0x90))](arg0);
}
