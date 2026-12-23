#include "game.h"

void fn_800A270C(void *, s32);

void fn_8008E9DC(void *arg0) {
    if ((s16) (*(s16 *)((u8 *)arg0 + 0x6EA)) != 0) {
        fn_800A270C(arg0, 0x64);
    }
}
