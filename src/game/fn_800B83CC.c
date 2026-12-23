#include "game.h"

extern void fn_800FE8C0(void *, s32, s32);
extern void fn_800A270C(void *, s32);

void fn_800B83CC(void *arg) {
    register u8 *value __asm__("r9") = (u8 *)arg + 0x5E8;
    if (*(s16 *)((u8 *)arg + 0xFAC) < 0) {
        fn_800FE8C0(arg, 3, 0);
    } else if (*(s16 *)(value + 0x102) != 0) {
        fn_800A270C(arg, 100);
    }
}
