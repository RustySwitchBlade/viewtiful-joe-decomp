#include "game.h"

void fn_800E73B0(s32, s32, s32);
extern f32 lbl_80202004[];
extern u8 lbl_80223DCC[];

void fn_800E6764(void *arg0) {
    if ((*(f32 *)((u8 *)arg0 + 0x78)) > lbl_80202004[0]) {
        fn_800E73B0(arg0, 0, lbl_80223DCC);
        return;
    }
    fn_800E73B0(arg0, 8, lbl_80223DCC);
}
