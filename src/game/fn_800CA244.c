#include "game.h"

void fn_8019CAC0(s32);
extern u8 lbl_80221114[];

void fn_800CA244(void *arg0) {
    ((void (**)(void *))lbl_80221114)[(*(u8 *)((u8 *)arg0 + 0xA4))](arg0);
    if ((*(f32 *)((u8 *)arg0 + 0xB4)) < 80.0f) {
        fn_8019CAC0(arg0);
    }
}
