#include "game.h"

void fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_8012A0E4(s32, s32);
extern f32 lbl_8020455C[];
extern f32 lbl_80204560[];
extern f32 lbl_80204564[];
extern f32 lbl_80204568[];

void fn_80115CE0(void) {
    fn_8012A0E4(0, 0);
    if (!((*(s32 *)((u8 *)lbl_803381B0 + 0x128)) & 0x08000000)) {
        fn_8009F3C4(-1, 0x6B707, 0xBA, 0, 0xFF, 0x202, 0xFF, 0, lbl_8020455C[0], lbl_80204560[0], lbl_80204564[0], lbl_80204568[0]);
    }
}
