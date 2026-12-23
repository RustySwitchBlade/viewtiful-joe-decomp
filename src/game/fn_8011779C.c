#include "game.h"

s32 fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8, u8);
extern f32 lbl_80204914[];
extern f32 lbl_80204918[];
extern f32 lbl_8020491C[];

void fn_8011779C(void) {
    fn_8009F3C4(-1, 0x6B707, 0xC, 0, 0xFF, lbl_80204914[0], lbl_80204918[0], lbl_80204918[0], lbl_8020491C[0], 0x100201, 0xFF, 0);
    fn_8009F3C4(-1, 0x6B707, 0xC, 0, 0xFF, lbl_80204914[0], lbl_80204918[0], lbl_80204918[0], lbl_8020491C[0], 0x100201, 0xFF, 0);
    lbl_803381B0->flagsA70 |= 0x100;
}
