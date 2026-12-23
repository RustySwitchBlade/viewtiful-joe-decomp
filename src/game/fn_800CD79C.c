#include "game.h"

void fn_8019CAC0(s32);

void fn_800CD79C(void *arg0) {
    f32 temp_f0;

    temp_f0 = (*(f32 *)((u8 *)arg0 + 0x98)) - 0.1f;
    (*(s32 *)((u8 *)arg0 + 0x10C)) = 0x01040100;
    (*(f32 *)((u8 *)arg0 + 0x98)) = temp_f0;
    if ((temp_f0 <= 0.2f)) {
        fn_8019CAC0(arg0);
    }
}
