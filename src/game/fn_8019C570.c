#include "game.h"

void fn_800D75D4(s32);

void fn_8019C570(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)arg0 + 0x790)) & 0x100000;
    if (temp_r9 != 0) {
        fn_800D75D4(1);
    }
    if ((*(s32 *)((u8 *)arg0 + 0x790)) & 0x200000) {
        fn_800D75D4(0xB);
    }
}
