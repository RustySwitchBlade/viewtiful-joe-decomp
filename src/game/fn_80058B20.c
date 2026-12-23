#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_80058B20(s32 arg0) {
    void *temp_r9;

    temp_r9 = arg0 + 0x5E8;
    if ((s16) (*(s16 *)((u8 *)temp_r9 + 0x102)) != 0) {
        if ((*(s32 *)((u8 *)(*(s32 *)((u8 *)temp_r9 + 0xC0)) + 0x38)) & 0x10) {
            fn_800FE8C0(arg0, 2, 5);
            return;
        }
        fn_800FE8C0(arg0, 2, 4);
    }
}
