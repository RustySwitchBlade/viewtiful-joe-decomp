#include "game.h"

void fn_8019C7CC(s32);
extern f32 lbl_80202C30[];
extern f32 lbl_80202C34[];

void fn_800F724C(void *arg0) {
    f32 temp_f0;

    temp_f0 = (f32) (f64) (*(u8 *)((u8 *)arg0 + 0x277)) - lbl_80202C30[0];
    if ((temp_f0 <= lbl_80202C34[0])) {
        (*(u8 *)((u8 *)arg0 + 0x277)) = 0U;
        fn_8019C7CC(arg0);
        return;
    }
    (*(u8 *)((u8 *)arg0 + 0x277)) = (u8) (s32) temp_f0;
}
