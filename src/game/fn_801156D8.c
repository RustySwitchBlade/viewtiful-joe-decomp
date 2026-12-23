#include "game.h"

void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void *fn_8009F4E8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8012A0E4(s32, s32);
extern f32 lbl_8020445C[];
extern f32 lbl_80204460[];
extern f32 lbl_80204464[];
extern f32 lbl_80204468[];
extern f32 lbl_8020446C[];
extern f32 lbl_80204470[];
extern f32 lbl_80204474[];
extern f32 lbl_80204478[];
extern f32 lbl_8020447C[];
extern f32 lbl_80204480[];
extern f32 lbl_80204484[];

void fn_801156D8(void) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;

    temp_r3 = fn_8009F4E8(-1, 0x1016B707, 0x32, 6, 0xFF, lbl_8020445C[0], lbl_80204460[0], lbl_80204464[0], lbl_80204468[0], 0x01000202, 0xFF, 0);
    if (temp_r3 != NULL) {
        (*(f32 *)((u8 *)temp_r3 + 0xA8)) = (f32) lbl_8020446C[0];
    }
    temp_r3_2 = fn_8009F4E8(-1, 0x1016B707, 0x98, 3, 0x400, lbl_8020445C[0], lbl_80204460[0], lbl_80204470[0], lbl_80204474[0], 0x01004202, 0xFF, 0);
    if (temp_r3_2 != NULL) {
        (*(f32 *)((u8 *)temp_r3_2 + 0xA8)) = (f32) lbl_8020446C[0];
    }
    temp_r3_3 = fn_8009F4E8(-1, 0x1016B707, 0x32, 6, 0xFF, lbl_8020445C[0], lbl_80204460[0], lbl_80204470[0], lbl_80204478[0], 0x01000202, 0xFF, 0);
    if (temp_r3_3 != NULL) {
        (*(f32 *)((u8 *)temp_r3_3 + 0xA8)) = (f32) lbl_8020446C[0];
    }
    if ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0x144)) < 0) {
        (*(s32 *)((u8 *)lbl_803381B0 + 0xAC0)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xAC0)) | 0x20000);
    }
    if (!((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x40000000)) {
        temp_r3_4 = fn_8009F3C4(-1, 0x1016B747, 0xA6, 0, 3, lbl_8020445C[0], lbl_8020445C[0], lbl_8020447C[0], lbl_80204480[0], 0x01000202, 0xFF, 0);
        if (temp_r3_4 != NULL) {
            (*(f32 *)((u8 *)temp_r3_4 + 0x9F0)) = (f32) lbl_80204484[0];
            (*(s32 *)((u8 *)temp_r3_4 + 0xA14)) = (s32) ((*(s32 *)((u8 *)temp_r3_4 + 0xA14)) | 0x20000000);
            (*(s32 *)((u8 *)temp_r3_4 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_4 + 0x8C)) | 0x40);
        }
    }
    fn_8012A0E4(0, 1);
}
