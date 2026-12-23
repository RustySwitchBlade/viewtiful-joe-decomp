#include "game.h"

void *fn_800C513C(s32, s32, s32);
void fn_80129D10(s32, s32);

void fn_80083AA4(void *arg0) {
    f32 temp_f11;
    f32 temp_f13;
    register u8 temp_r11 asm("r11");
    void *temp_r3;

    temp_f11 = lbl_803381B0->value52484;
    if (!(lbl_803381B0->flagsA80 & 0x2000)) {
        temp_f13 = (*(f32 *)((u8 *)arg0 + 0x7EC)) - (temp_f11 * 1.4f);
        (*(f32 *)((u8 *)arg0 + 0x7EC)) = temp_f13;
        if (temp_f13 < -9.0f) {
            (*(f32 *)((u8 *)arg0 + 0x7EC)) = (f32) -9.0f;
        }
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) (((*(f32 *)((u8 *)arg0 + 0x7EC)) * temp_f11) + (*(f32 *)((u8 *)arg0 + 0x64)));
    }
    temp_r11 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r11) {
    case 0:
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) (temp_r11 + 1);
        (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x17C)) & 0x8FFFFFFF);
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);

    case 1:
        if ((*(f32 *)((u8 *)arg0 + 0x64)) < ((*(f32 *)((u8 *)arg0 + 0x2D4)) + 20.0f)) {
            temp_r3 = fn_800C513C(0x120, 1, arg0 + 0x19C);
            if (temp_r3 != NULL) {
                (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 0x2000);
                (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) 0.1f;
            }
            fn_80129D10(0, 0x6F);
            (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF);
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
        }
        return;
    }
}
