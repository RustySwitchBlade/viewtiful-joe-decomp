#include "game.h"

void fn_8019C7CC(void *);

void fn_800EC864(void *arg0) {
    register u8 temp_r9 asm("r9");

    temp_r9 = (*(u8 *)((u8 *)arg0 + 0x277)) - 8;
    (*(u8 *)((u8 *)arg0 + 0x277)) = temp_r9;
    if (temp_r9 <= 7U) {
        fn_8019C7CC(arg0);
    }
}
