#include "game.h"

void fn_800E2288();
void fn_801A94E0();
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s32, s32, s32, s32, s32, s32, s32, s32);
void fn_801A9BEC(s32, s32, s32, s32);
extern s32 lbl_80338248;

void fn_801AD060(s32 arg0) {
    fn_801A9BEC(4, lbl_80338248 + 0x4C, 0x805C8000, 0);
    fn_801A94E0();
    fn_801A9614(0, -0xC0, 4, 5, 1, 0);
    fn_801A9AE4(2, 2, 0x202, 0x1C2, 0, 0, 0x100, 0x100);
    if (arg0 > 1) {
        fn_801A9AE4(2, 2, 0x1FE, 0x1C2, 0, 0, 0x100, 0x100);
        if (arg0 > 2) {
            fn_801A9AE4(2, -2, 0x202, 0x1BE, 0, 0, 0x100, 0x100);
            if (arg0 > 3) {
                fn_801A9AE4(-2, -2, 0x1FE, 0x1BE, 0, 0, 0x100, 0x100);
                fn_800E2288();
            }
        }
    }
}
