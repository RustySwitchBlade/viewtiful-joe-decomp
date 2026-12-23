#include "game.h"

void fn_800EA618(void *, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void PSMTXMultVec(s32, void *, void *);

void fn_800B5D00(void *arg0) {
    void *temp_r4;

    if ((s32) (*(s32 *)((u8 *)arg0 + 0x250)) != 0) {
        temp_r4 = arg0 + 0x60;
        PSMTXMultVec((*(s32 *)((u8 *)arg0 + 0x254)), temp_r4, temp_r4);
        fn_800EA618(arg0 + 0x250, 0, 0);
    }
    fn_800FE8C0(arg0, 3, 0);
}
