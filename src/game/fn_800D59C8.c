#include "game.h"

void fn_800D5D38(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
s32 fn_80129D10(s32, s32);
void *memset();

void fn_800D59C8(void *arg0) {
    u8 temp_r11;

    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r11) {
    case 0:
        fn_80129D10(0, 0xBE);
        (*(s32 *)((u8 *)arg0 + 0xB8)) = fn_800E28FC(0x04000000, 0, -1, 0x64, 0);
        fn_800D5D38();
        (*(u8 *)((u8 *)arg0 + 0x91)) = 1U;
        return;
    case 1:
        if (fn_800E2A20((*(s32 *)((u8 *)arg0 + 0xB8))) != 0) {
            (*(u8 *)((u8 *)arg0 + 0x91)) = 2U;
            return;
        }
        return;
    case 2:
        lbl_803381B0->flagsA70 |= 0x4000;
        (*(u8 *)((u8 *)arg0 + 0x91)) = temp_r11;
        memset(arg0, 0, 0x120);
        break;
    }
}
