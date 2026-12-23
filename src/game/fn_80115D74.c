#include "game.h"

s32 fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_8012A0E4(s32, s32);
extern f32 lbl_8020458C[];
extern f32 lbl_80204590[];
extern f32 lbl_80204594[];
extern f32 lbl_80204598[];
extern f32 lbl_8020459C[];
extern f32 lbl_802045A0[];
extern f32 lbl_802045A4[];
extern f32 lbl_802045A8[];
extern f32 lbl_802045AC[];

void fn_80115D74(void) {
    fn_8009F3C4(-1, 0x10160007, 0xAF, 0x80, 0xFF, 0x01000202, 0xFF, 0, lbl_8020458C[0], lbl_80204590[0], lbl_80204594[0], lbl_80204598[0]);
    fn_8009F3C4(-1, 0x10160007, 0xAF, 0x80, 0xFF, 0x01000202, 0xFF, 0, lbl_8020458C[0], lbl_80204590[0], lbl_80204594[0], lbl_8020459C[0]);
    fn_8009F3C4(-1, 0x10160007, 0xAF, 0x80, 0xFF, 0x01000202, 0xFF, 0, lbl_8020458C[0], lbl_80204590[0], lbl_80204594[0], lbl_802045A0[0]);
    fn_8009F3C4(-1, 0x10160007, 0xAF, 0, 0xFF, 0x01000202, 0xFF, 0, lbl_8020458C[0], lbl_80204590[0], lbl_802045A4[0], lbl_802045A8[0]);
    fn_8009F3C4(-1, 0x10160007, 0xAF, 0, 0xFF, 0x01000202, 0xFF, 0, lbl_8020458C[0], lbl_80204590[0], lbl_802045A4[0], lbl_802045AC[0]);
    fn_8012A0E4(0, 0);
}
