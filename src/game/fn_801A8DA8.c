#include "game.h"

void fn_8019CAC0(s32);

void fn_801A8DA8(void *arg0) {
    { s32 temp_value = (*(s32 *)((u8 *)arg0 + 0x774)); if (temp_value != 0) {
        (*(s32 *)((u8 *)arg0 + 0x774)) = 0;
        fn_8019CAC0(temp_value);
    } }
}
