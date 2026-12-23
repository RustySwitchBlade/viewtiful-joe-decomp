#include "game.h"

void fn_800F3B6C(void *arg0) {
    void *temp_r9;

    temp_r9 = (*(s32 *)((u8 *)arg0 + 0x304));
    if (temp_r9 != NULL) {
        (*(u8 *)((u8 *)temp_r9 + 0x5)) = 1;
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
