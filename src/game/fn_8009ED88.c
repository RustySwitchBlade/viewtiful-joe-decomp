#include "game.h"

void fn_800FE8C0(void *, s32, s32);
extern f32 lbl_80338168;

void fn_8009ED88(void *arg0) {
    f32 temp_f0;
    register s16 temp_r11 asm("r11");
    s32 temp_r9_2;
    register u8 temp_r10 asm("r10");
    void *temp_r9;

    temp_r10 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r10) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
        (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA14)) & 0x9FFFFFFF);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) (temp_r10 + 1);
        return;
    case 1:
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0xFE0));
        if (temp_r9 != NULL) {
            (*(s32 *)((u8 *)temp_r9 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r9 + 0xD0)) | 0x1000);
        }
        (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x17C)) | 0x08000000) & 0xDFFFFFFF);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        return;
    case 2:
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_80338168;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
        if (temp_f0 >= 5.0f) {
            temp_r11 = (*(u16 *)((u8 *)arg0 + 0xA2)) - 1;
            (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
            (*(u16 *)((u8 *)arg0 + 0xA2)) = (u16) temp_r11;
            if (temp_r11 <= 0) {
                (*(u16 *)((u8 *)arg0 + 0xA2)) = 0U;
                temp_r9_2 = (*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFEF;
                (*(s32 *)((u8 *)arg0 + 0x7A8)) = temp_r9_2;
                fn_800FE8C0(arg0, 1, 0);
            }
        }
        return;
    }
}


void fn_8009EEB4(void *arg0) {
    f32 temp_f0;
    f32 temp_f13;
    s32 var_r0;
    void *temp_r9;
    switch ((s32) (*(u8 *)((u8 *)arg0 + 0x92))) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
        (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA14)) & 0xDFFFFFFF);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
        return;
    case 1:
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0xFE0));
        if (temp_r9 != NULL) {
            (*(s32 *)((u8 *)temp_r9 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r9 + 0xD0)) & 0xFFFFEFFF);
        }
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_80338168;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f13;
        if ((s32) ((s32) temp_f13 % 6) <= 2) {
            var_r0 = ((*(s32 *)((u8 *)arg0 + 0x17C)) | 0x08000000) & 0xDFFFFFFF;
        } else {
            var_r0 = ((*(s32 *)((u8 *)arg0 + 0x17C)) & 0xF7FFFFFF) | 0x20000000;
        }
        (*(s32 *)((u8 *)arg0 + 0x17C)) = var_r0;
        __asm__ volatile("" ::: "memory");
        if (((*(f32 *)((u8 *)arg0 + 0xA4)) >= 40.0f)) {
            (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x17C)) & 0xF7FFFFFF) | 0x20000000);
            (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
            return;
        }
        return;
    case 2:
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
            temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + lbl_80338168;
            (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
            if ((temp_f0 >= 1800.0f)) {
                (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
                (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA14)) | 0x20000000);
            }
        }
        break;
    }
}
