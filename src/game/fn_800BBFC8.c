#include "game.h"

void fn_800E348C(void *, s32, s32, s32, s32);
void fn_800E36CC(void *);

void fn_800BBFC8(void *arg0) {
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x92)) == 0) {
        fn_800E348C(arg0, 0, 0, 0, 0);
        fn_800E36CC(arg0);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
    }
}
