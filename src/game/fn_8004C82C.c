#include "game.h"

s32 fn_800E95A8(s32, s32);
void fn_800FE8C0(s32, s32, s32);
s32 fn_8019D630(void);
extern f32 lbl_801FA110[];

void fn_8004C82C(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x7C8)) = (f32) lbl_801FA110[0];
    if (fn_800E95A8(arg0, ((u8 *)&lbl_802C6280)) != 0) {
        if (fn_8019D630() & 1) {
            fn_800FE8C0(arg0, 1, 4);
            return;
        }
        fn_800FE8C0(arg0, 1, 3);
        return;
    }
    fn_800FE8C0(arg0, 1, 1);
}
