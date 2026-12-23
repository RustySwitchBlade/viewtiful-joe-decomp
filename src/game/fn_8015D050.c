#include "game.h"

void fn_8018D1FC(s32, s32, s32, s32, s32);
extern u8 lbl_80243CFC[];
extern u8 lbl_80243D2C[];
extern u8 lbl_80243FB0[];
extern u8 lbl_80243FE0[];

void fn_8015D050(void *arg0) {
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x124)) & 0x40) {
        fn_8018D1FC(arg0, 6, lbl_80243FE0, lbl_80243FB0, 0);
        return;
    }
    fn_8018D1FC(arg0, 6, lbl_80243D2C, lbl_80243CFC, 0);
}
