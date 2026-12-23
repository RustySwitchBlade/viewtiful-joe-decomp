#include "game.h"

void fn_800D5D38(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800E2A5C(s32);
void memset();

void fn_800D58F0(void *arg0) {
    register u16 temp_r9 asm("r9");
    register u8 temp_r0 asm("r0");

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r0) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0xB8)) = fn_800E28FC(0x04000000, 0, 0x80, 5, 0);
        fn_800D5D38();
        (*(u8 *)((u8 *)arg0 + 0x91)) = 1U;
        (*(u16 *)((u8 *)arg0 + 0x9C)) = 0x3CU;
        return;
    case 1:
        temp_r9 = (*(u16 *)((u8 *)arg0 + 0x9C)) - 1;
        (*(u16 *)((u8 *)arg0 + 0x9C)) = temp_r9;
        if (temp_r9 & 0x8000) {
            fn_800E2A5C((*(s32 *)((u8 *)arg0 + 0xB8)));
            fn_800E28FC(0x14000000, 0x80, 0, 0xA, 0);
            (*(u8 *)((u8 *)arg0 + 0x91)) = 2U;
            return;
        }
        return;
    case 2:
        memset(arg0, 0, 0x120);
        break;
    }
}
