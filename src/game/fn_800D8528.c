#include "game.h"

void fn_800D8414(s32, s32);

void fn_800D8528(void *arg0, s32 arg1) {
    s32 temp_r9;

    if ((arg0 != NULL) && ((*(s32 *)((u8 *)arg0 + 0x8C)) & 1)) {
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0xF90)) & 1;
        if (temp_r9 != 0) {
            fn_800D8414(arg0 + 0xF90, arg1);
        }
        if ((*(s32 *)((u8 *)arg0 + 0xF9C)) & 1) {
            fn_800D8414(arg0 + 0xF9C, arg1);
        }
    }
}
