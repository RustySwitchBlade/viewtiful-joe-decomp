#include "game.h"

void fn_800A270C(void *, s32);
void fn_800FE8C0(void *, s32, s32);

void fn_800BC1E0(void *arg0) {
    if ((s16) (*(s16 *)((u8 *)arg0 + 0x6EA)) != 0) {
        fn_800A270C(arg0, 0x64);
        if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) <= 0) {
            fn_800FE8C0(arg0, 3, 0);
        }
    }
}
