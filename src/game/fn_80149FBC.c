#include "game.h"

void fn_800E28FC(s32, s32, s32, s32, s32);

void fn_80149FBC(void *arg0) {
    register u16 temp_r9 asm("r9");
    register u8 temp_r0 asm("r0");

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0xCE));
    switch ((s32) temp_r0) {
    case 0:
        fn_800E28FC(0x04000000, 0, 0xFF, 0x7B, 0);
        (*(u16 *)((u8 *)arg0 + 0x9C)) = 0x78U;
        (*(u8 *)((u8 *)arg0 + 0xCE)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xCE)) + 1);
        return;
    case 1:
        temp_r9 = (*(u16 *)((u8 *)arg0 + 0x9C)) - 1;
        (*(u16 *)((u8 *)arg0 + 0x9C)) = temp_r9;
        if (temp_r9 & 0x8000) {
            (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
        }
        return;
    }
}
