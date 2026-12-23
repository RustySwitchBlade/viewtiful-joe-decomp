#include "game.h"

void fn_8019C228();

void fn_8019C964(void *arg0) {
    s32 temp_r9;

    if (arg0 != NULL) {
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0x8C)) & 1;
        if (temp_r9 != 0) {
            fn_8019C228();
        }
    }
}
