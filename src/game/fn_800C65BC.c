#include "game.h"

f32 cosf(f32);
s32 fn_800C3358(s32, s32);
s32 fn_800C4C4C(s32);

void fn_800C65BC(void *arg0) {
    f32 temp_f0;
    f32 temp_f13;
    void *temp_r29;
    void *temp_r30;

    temp_f13 = (*(f32 *)((u8 *)arg0 + 0x9C));
    temp_r30 = arg0 + 0x114;
    temp_r29 = (*(s32 *)((u8 *)arg0 + 0x258));
    (*(f32 *)((u8 *)arg0 + 0x98)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x98)) + temp_f13);
    if (fn_800C3358(arg0, 0x122) != 0) {
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xB4)) + 24.0f;
        (*(f32 *)((u8 *)arg0 + 0xB4)) = temp_f0;
        if (temp_f0 > 255.0f) {
            (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) 64.0f;
        }
        if ((temp_r29 != NULL) && ((s32) (*(u8 *)((u8 *)temp_r29 + 0x97)) == 3) && ((*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x258)) + 0x7A8)) & 0x1000)) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 0x1000);
            } else {
                (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) & 0xFFFFEFFF);
            }
        }
    } else {
        (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB4)) + (2.0f * cosf((*(f32 *)((u8 *)temp_r30 + 0x8)))));
        (*(f32 *)((u8 *)temp_r30 + 0x8)) = (f32) ((*(f32 *)((u8 *)temp_r30 + 0x8)) + 0.03f);
    }
    (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB4)) * (*(f32 *)((u8 *)arg0 + 0xC4)));
    if (fn_800C4C4C(arg0) == 1) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
}
