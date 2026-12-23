#include "game.h"

void fn_800E3330(s32);
void TitleUpdate();
s32 memset();
extern f32 lbl_8020D7E8[];
extern u8 lbl_8030BAE0[];
extern u8 *lbl_80338244;

void TitleState(void) {
    memset(lbl_8030BAE0, 0, 0x294);
    lbl_80338244 = lbl_8030BAE0;
    lbl_803381B0->value52478 = lbl_8020D7E8[0];
loop_1:
    TitleUpdate();
    fn_800E3330(1);
    goto loop_1;
}
