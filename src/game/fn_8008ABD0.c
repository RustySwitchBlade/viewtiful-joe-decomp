#include "game.h"

extern f32 lbl_8033813C;
typedef struct BitWork { u8 pad[0xA90]; u32 bits[2]; } BitWork;

void fn_8008ABD0(void *arg0) {
    f32 temp_f0;
    f32 temp_f13;
    s32 *temp_r11_3;
    s32 temp_r11_2;
    s32 var_r0;
    u16 temp_r9;
    u32 *temp_r10;
    void *temp_r7;
    temp_r7 = (*(s32 *)((u8 *)arg0 + 0x1060));
    switch ((s32) (*(u8 *)((u8 *)arg0 + 0x92))) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        return;
    case 1:
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0xA8)) + lbl_8033813C;
        (*(f32 *)((u8 *)arg0 + 0xA8)) = temp_f13;
        if ((s32) ((s32) temp_f13 % 10) <= 4) {
            var_r0 = (*(s32 *)((u8 *)temp_r7 + 0x17C)) | 0x200000;
        } else {
            var_r0 = (*(s32 *)((u8 *)temp_r7 + 0x17C)) & 0xFFDFFFFF;
        }
        (*(s32 *)((u8 *)temp_r7 + 0x17C)) = var_r0;
        __asm__ volatile("" ::: "memory");
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_8033813C;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
        if (temp_f0 > 30.0f) {
            temp_r9 = (*(u16 *)((u8 *)arg0 + 0xA2));
            temp_r11_2 = (s16) temp_r9 >> 5;
            ((BitWork *)lbl_803381B0)->bits[temp_r11_2] |= 0x80000000U >> (temp_r9 & 0x1F);
            temp_r11_3 = (*(s32 *)((u8 *)arg0 + 0x304));
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
            *temp_r11_3 &= 0xFBFFFFFF;
            (*(s32 *)((u8 *)temp_r7 + 0x17C)) = (s32) ((*(s32 *)((u8 *)temp_r7 + 0x17C)) & 0xFFDFFFFF);
        }
        return;
    }
}
