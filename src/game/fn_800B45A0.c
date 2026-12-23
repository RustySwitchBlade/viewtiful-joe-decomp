#include "game.h"

s32 fn_800A42C4(s32, s32, s32, s32, s32);
s32 fn_800E36CC(s32);
void fn_800FE8C0(s32, s32, s32);
void fn_80129E1C(s32, s32, s32);

void fn_800B45A0(void *arg0) {
    s32 temp_r0;
    u8 temp_r30;

    temp_r30 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r30) {
    case 0:
        fn_800A42C4(arg0, 0xA, 0, 0x10, 0);
        fn_80129E1C(arg0, 0xE, 1);
        (*(u8 *)((u8 *)arg0 + 0x830)) = temp_r30;
        if (++(*(s16 *)((u8 *)arg0 + 0xFB4)) > 9) {
            temp_r0 = (*(s32 *)((u8 *)arg0 + 0x7A8));
            if (temp_r0 & 1) {
                (*(u16 *)((u8 *)arg0 + 0xFB4)) = (u16) temp_r30;
                (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) (temp_r0 | 0x30);
                fn_800FE8C0(arg0, 1, 0x20);
                return;
            }
        }
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
    case 1:
        if (fn_800E36CC(arg0) != 0) {
            (*(u8 *)((u8 *)arg0 + 0x830)) = 0U;
            if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) <= 0) {
                fn_800FE8C0(arg0, 3, 0);
                return;
            }
            fn_800FE8C0(arg0, 1, 0xF);
        } else {
            return;
        }
        break;
    }
}
