#include "game.h"

void fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_800E36CC(s32);
void fn_800FE8C0(s32, s32, s32);

void fn_8000F5C8(void *arg0) {
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r0) {
    case 0:
        fn_800E348C(arg0, 0x27, 0, 0, 2);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        if (fn_800E36CC(arg0) != 0) {
            (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
            if (((*(f32 *)((u8 *)arg0 + 0x7DC)) <= 0.0f)) {
                if (((s32) (*(u8 *)((u8 *)arg0 + 0x94)) == 0x4C) && ((s32) (*(u8 *)((u8 *)arg0 + 0x7D5)) != 0)) {
                    fn_800FE8C0(arg0, 1, 0x1E);
                    return;
                }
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
