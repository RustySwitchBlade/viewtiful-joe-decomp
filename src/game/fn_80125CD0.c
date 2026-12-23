#include "game.h"

void fn_8012587C(s32);
s32 fn_80125F9C(s32);

void fn_80125CD0(void *arg0) {
    s32 temp_r3;
    u8 temp_r9;

    temp_r3 = fn_80125F9C(0);
    if ((s32) (*(s32 *)((u8 *)arg0 + 0x34)) != temp_r3) {
        (*(s32 *)((u8 *)arg0 + 0x34)) = temp_r3;
        (*(u8 *)((u8 *)arg0 + 0xB)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xB)) | 5);
    }
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x98)) != 0) {
        if (!((*(u16 *)((u8 *)arg0 + 0x0)) & 0x200)) {
            (*(u16 *)((u8 *)arg0 + 0x52)) = (u16) (*(u16 *)((u8 *)arg0 + 0x46));
        }
        (*(u16 *)((u8 *)arg0 + 0x50)) = (s16) ((*(s16 *)((u8 *)arg0 + 0x52)) / 100);
        fn_8012587C(arg0);
        temp_r9 = (*(u8 *)((u8 *)arg0 + 0x9));
        (*(u8 *)((u8 *)arg0 + 0x9)) = 6U;
        (*(u8 *)((u8 *)arg0 + 0xA)) = temp_r9;
    }
}
