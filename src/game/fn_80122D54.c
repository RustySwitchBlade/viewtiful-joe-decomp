#include "game.h"

void fn_80122DDC();
void fn_80122DF8(void *, s16, s16);

void fn_80122D54(void *arg0) {
    s32 temp_r0;

    temp_r0 = (*(s32 *)((u8 *)arg0 + 0xC));
    if (temp_r0 != 0) {
        if (temp_r0 & 4) {
            (*(s32 *)((u8 *)arg0 + 0xC)) = (s32) (temp_r0 & 0xFFFFFFFB);
            fn_80122DDC();
            return;
        }
        if (temp_r0 & 1) {
            (*(s32 *)((u8 *)arg0 + 0xC)) = (s32) (temp_r0 & 0xFFFFFFFE);
            fn_80122DF8(arg0, (*(s16 *)((u8 *)arg0 + 0x1C)), (*(s16 *)((u8 *)arg0 + 0x1E)));
            return;
        }
        if (temp_r0 & 2) {
            (*(s32 *)((u8 *)arg0 + 0xC)) = (s32) (temp_r0 & 0xFFFFFFFD);
            fn_80122DF8(arg0, 0x32, 0);
        }
    }
}
