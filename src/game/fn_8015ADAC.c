#include "game.h"

s32 fn_8009F7C4(s32);
void fn_80190A04(void *, s32, s32, s32, s32);

void fn_8015ADAC(void *arg0) {
    u8 temp_r30;

    temp_r30 = (*(u8 *)((u8 *)arg0 + 0x90));
    switch ((s32) temp_r30) {
    case 0:
        if (fn_8009F7C4(3) != 0) {
            (*(u8 *)((u8 *)arg0 + 0x91)) = temp_r30;
            (*(u8 *)((u8 *)arg0 + 0x92)) = temp_r30;
            (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
            return;
        }
        return;
    case 1:
        fn_80190A04(arg0, 3, 0, 3, 0);
        break;
    }
}
