#include "game.h"

void fn_80096E88(void *, s32);
void fn_800A3F44(void *, s32);
void fn_8019D960(void *);

void fn_80096530(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    fn_800A3F44(arg0, 1);
    if (!((*(s32 *)((u8 *)arg0 + 0xA14)) & 0x40000000)) {
        fn_80096E88(arg0, -1);
    }
    fn_8019D960(arg0);
}
