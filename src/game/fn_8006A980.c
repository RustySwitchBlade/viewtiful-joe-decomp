#include "game.h"

void fn_800A270C(void *, s32);
void fn_800FE8C0(void *, s32, s32);

void fn_8006A980(void *arg0) {
    s32 temp_r0;
    void *temp_r30;
    void *temp_r9;

    temp_r9 = arg0 + 0x5E8;
    if ((s16) (*(s16 *)((u8 *)temp_r9 + 0x102)) != 0) {
        temp_r30 = (*(s32 *)((u8 *)temp_r9 + 0xC0));
        fn_800A270C(arg0, 0x64);
        if (((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) <= 0) || (temp_r0 = (*(s32 *)((u8 *)temp_r30 + 0x38)), (((temp_r0 & 0x100000) == 0) == 0))) {
            fn_800FE8C0(arg0, 3, 0);
            return;
        }
        if (temp_r0 & 0x40) {
            fn_800FE8C0(arg0, 2, 6);
            return;
        }
        if (temp_r0 & 0x10) {
            fn_800FE8C0(arg0, 2, 5);
            return;
        }
        fn_800FE8C0(arg0, 2, 4);
    }
}
