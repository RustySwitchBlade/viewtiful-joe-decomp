#include "game.h"

s32 fn_800D7A54(void *);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);

void fn_801424B0(void *arg0) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0xCC));
    switch ((s32) temp_r0) {
    case 0:
        if (fn_800D7A54(arg0) != 0) {
            fn_8012A1C0(0);
            (*(u8 *)((u8 *)arg0 + 0xCC)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xCC)) + 1);
            return;
        }
        return;
    case 1:
        if (fn_8012A200(0) != 0) {
            fn_8012A0E4(0, 9);
            (*(u8 *)((u8 *)arg0 + 0xCC)) = 4U;
        }
        break;
    }
}
