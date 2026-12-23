#include "game.h"

s32 fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8012A0E4(s32, s32);
extern f32 lbl_802045C0[];
extern f32 lbl_802045C4[];
extern f32 lbl_802045C8[];
extern f32 lbl_802045CC[];
extern f32 lbl_802045D0[];

typedef struct View0 { u8 pad0[0x128]; s32 v128; u8 pad12C[0xB30]; s32 vC5C; } View0;
void fn_80115EF4(void) {
    fn_8009F3C4(-1, 0x6B707, 0x60, 1, 0xFF, lbl_802045C0[0], lbl_802045C0[0], lbl_802045C4[0], lbl_802045C8[0], 0x01000202, 0xFF, 0);
    fn_8009F3C4(-1, 0x6B707, 0x60, 0, 0xFF, lbl_802045C0[0], lbl_802045C0[0], lbl_802045C4[0], lbl_802045CC[0], 0x01000202, 0xFF, 0);
    fn_8009F3C4(-1, 0x6B707, 0x60, 0, 0xFF, lbl_802045C0[0], lbl_802045C0[0], lbl_802045C4[0], lbl_802045D0[0], 0x01000202, 0xFF, 0);
    fn_8012A0E4(0, 0xA);
    ((View0 *)lbl_803381B0)->v128 = (s32) (((View0 *)lbl_803381B0)->v128 | 0x7C00);
    ((View0 *)lbl_803381B0)->vC5C = (s32) (((View0 *)lbl_803381B0)->vC5C | 0xC0000000);
}
