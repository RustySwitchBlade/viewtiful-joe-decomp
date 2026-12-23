#include "game.h"

s32 fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void *fn_8009F4E8(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_802084A8[];
extern f32 lbl_802084AC[];
extern f32 lbl_802084B0[];
extern f32 lbl_802084B4[];
extern f32 lbl_802084B8[];
extern f32 lbl_802084BC[];
extern f32 lbl_802084C0[];
extern f32 lbl_802084C4[];

void fn_8014B990(void *arg0) {
    u8 temp_r0;
    void *temp_r3;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r0) {
    case 0:
        temp_r3 = fn_8009F4E8(-1, 0x1016B707, 0x32, 4, 0xFF, 0x01004202, 0xFF, 0, lbl_802084A8[0], lbl_802084AC[0], lbl_802084B0[0], lbl_802084B4[0]);
        if (temp_r3 != NULL) {
            if ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x40000000) {
                (*(u8 *)((u8 *)temp_r3 + 0x95)) = 3;
            }
            (*(f32 *)((u8 *)temp_r3 + 0xA8)) = (f32) lbl_802084B8[0];
            (*(s32 *)((u8 *)arg0 + 0xD8)) = temp_r3;
        }
        (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
        return;
    case 1:
        if ((*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) & 0x80) {
            (*(s32 *)((u8 *)arg0 + 0xDC)) = fn_8009F3C4(-1, 0x1016B707, 0x5C, 2, 2, 0x01000202, 0xFF, 0, lbl_802084BC[0], lbl_802084C0[0], lbl_802084B4[0], lbl_802084C4[0]);
            fn_800FE8C0(arg0, 1, 0);
        }
        return;
    }
}
