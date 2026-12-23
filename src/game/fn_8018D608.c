#include "game.h"

void *fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern f32 lbl_8020CDF8[];
extern f32 lbl_8020CDFC[];

void fn_8018D608(void *arg0, void *arg1) {
    u8 var_r10;
    u8 var_r3;
    void *temp_r3;

    if (arg0 != NULL) {
        var_r3 = (*(u8 *)((u8 *)arg0 + 0x831));
        var_r10 = (*(u8 *)((u8 *)arg0 + 0x794));
    } else {
        var_r3 = 0xFF;
        var_r10 = 0;
    }
    temp_r3 = fn_8009F3C4(0, 0x6B707, 0x75, 1, 0xFF, 0x1202, var_r3, var_r10, lbl_8020CDF8[0], (*(f32 *)((u8 *)arg1 + 0x0)), (*(f32 *)((u8 *)arg1 + 0x4)), (*(f32 *)((u8 *)arg1 + 0x8)));
    if (temp_r3 != NULL) {
        (*(f32 *)((u8 *)temp_r3 + 0x7EC)) = (f32) lbl_8020CDFC[0];
    }
}
