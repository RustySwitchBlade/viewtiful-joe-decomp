#include "game.h"

u8 *fn_8019D610(s32, s32);

typedef struct View0 { s32 v0; s32 v4; s32 v8; } View0;
typedef struct View1 { u8 pad0[0x84]; s32 v84; } View1;
void fn_800EA618(void *arg0, u8 *arg1, s32 arg2) {
    u8 *var_r9_2;
    void *var_r9;

    if (arg1 != NULL) {
        ((View0 *)arg0)->v0 = arg1;
        ((View0 *)arg0)->v8 = arg2;
        switch (arg2) {
        case -1:
            ((View0 *)arg0)->v4 = arg1;
            return;
        case -2:
            var_r9 = (u8 *)lbl_803381B0 + 0x50000;
            goto block_15;
        case -3:
            var_r9_2 = &lbl_803381B0->pad1DD0[0x2C];
            goto block_16;
        default:
            ((View0 *)arg0)->v4 = fn_8019D610(((View1 *)arg1)->v84, arg2);
            return;
        }
    } else {
        if (arg2 == -3) {
            if ((s32) lbl_803381B0->flagsA70 < 0) {
                ((View0 *)arg0)->v8 = arg2;
                ((View0 *)arg0)->v0 = arg1;
                ((View0 *)arg0)->v4 = &lbl_803381B0->pad1DD0[0x2C];
                return;
            }
            ((View0 *)arg0)->v8 = -2;
            ((View0 *)arg0)->v4 = &lbl_803381B0->pad1DD0[0x4C3EC];
            __asm__ volatile("" ::: "memory");
            ((View0 *)arg0)->v0 = arg1;
            __asm__ volatile("" ::: "memory");
            return;
        }
        ((View0 *)arg0)->v8 = -2;
        var_r9 = (u8 *)lbl_803381B0 + 0x50000;
        ((View0 *)arg0)->v0 = arg1;
        __asm__ volatile("" ::: "memory");
block_15:
        var_r9_2 = var_r9 - 0x1E44;
block_16:
        ((View0 *)arg0)->v4 = var_r9_2;
    }
}
