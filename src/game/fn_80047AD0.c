#include "game.h"

void fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_800E36CC(s32);
void fn_800FE8C0(s32, s32, s32);

void fn_80047AD0(void *arg0) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r0) {
    case 0:
        fn_800E348C(arg0, 0x1F, 0, 0, 2);
        (*(f32 *)((u8 *)arg0 + 0x7C4)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        if (fn_800E36CC(arg0) != 0) {
            (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
            if (((*(f32 *)((u8 *)arg0 + 0x7DC)) <= 0.0f)) {
                fn_800FE8C0(arg0, 1, 1);
                return;
            }
            fn_800FE8C0(arg0, 1, 7);
        } else {
            return;
        }
        break;
    }
}
