#include "game.h"

f32 fn_800E9510(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FB534[];
extern f32 lbl_801FB538[];

void fn_80063AB4(s32 arg0) {
    f32 temp_f1;

    temp_f1 = fn_800E9510(arg0, ((u8 *)&lbl_802C6280));
    if (!(temp_f1 > lbl_801FB534[0]) || !(temp_f1 < lbl_801FB538[0])) {
        fn_800FE8C0(arg0, 1, 2);
        return;
    }
    fn_800FE8C0(arg0, 1, 4);
}
