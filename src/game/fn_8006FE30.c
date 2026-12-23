#include "game.h"

void fn_800DD9A0(void *, void *);
extern u8 lbl_8021950C[];

void fn_8006FE30(void *arg0) {
    s32 temp_r0;

    temp_r0 = (*(s32 *)((u8 *)arg0 + 0x8C)) & ~0x1700;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = temp_r0;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0x25) {
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (temp_r0 | 0x2000);
        fn_800DD9A0(arg0, lbl_8021950C);
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
