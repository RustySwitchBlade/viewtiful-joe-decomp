#include "game.h"

s32 fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800F47C8(s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_8012A0E4(s32, s32);
void fn_801894D8(s32);
extern f32 lbl_80204498[];
extern f32 lbl_8020449C[];
extern f32 lbl_802044A0[];
extern f32 lbl_802044A4[];
extern f32 lbl_802044A8[];
extern f32 lbl_802044AC[];
extern f32 lbl_802044B0[];
extern f32 lbl_802044B4[];
extern f32 lbl_802044B8[];
extern f32 lbl_802044BC[];

void fn_801158B0(void) {
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)lbl_803381B0 + 0x11C)) & 0x8000;
    if (temp_r9 != 0) {
        fn_8009F3C4(-1, 0x6B707, 1, 0, 0xFF, 0x300201, 0xFF, 0, lbl_80204498[0], lbl_8020449C[0], lbl_802044A0[0], lbl_802044A4[0]);
        fn_801894D8(1);
        (*(s32 *)((u8 *)lbl_803381B0 + 0xC5C)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xC5C)) | 0x80000000);
        fn_8012A0E4(0, 3);
    } else {
        fn_8012A0E4(0, 4);
    }
    fn_800F47C8(-1, 0x40047, 0x2D, 0, 0xFF, 0x202, 0, lbl_8020449C[0], lbl_802044A8[0], lbl_802044AC[0], lbl_802044B0[0]);
    fn_800E28FC(0x14000000, 0xFF, 0, 0x50, 0);
    fn_800F47C8(-1, 0x40007, 0x7E, 1, 0xFF, 0x202, 0, lbl_8020449C[0], lbl_802044B4[0], lbl_802044B8[0], lbl_802044BC[0]);
}
