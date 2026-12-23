#include "game.h"

void *fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void *fn_8009F844(s32);

void fn_8015BA88(void *arg0) {
    f32 temp_f0;
    u8 temp_r0;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x90));
    switch ((s32) temp_r0) {
    case 0:
        fn_8009F3C4(-1, 0x6B707, 0xA8, 0, 0xFF, 0x100201, 0xFF, 0, 3.1415927f, 0.0f, 700.0f, 9905.0f);
        (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
        return;
    case 1:
        temp_r3 = fn_8009F844(0xB7);
        if (temp_r3 == NULL) {
            temp_r3_2 = fn_8009F3C4(-1, 0x6B707, 0xB7, 0, 0xFF, 0x202, 0xFF, 0, 0.0f, 250.0f, 400.0f, 10149.0f);
            if (temp_r3_2 != NULL) {
                (*(s32 *)((u8 *)temp_r3_2 + 0xA14)) = (s32) ((*(s32 *)((u8 *)temp_r3_2 + 0xA14)) | 0x10000000);
                (*(f32 *)((u8 *)temp_r3_2 + 0x9F4)) = (f32) 200.0f;
            }
        } else {
            temp_f0 = (*(f32 *)((u8 *)temp_r3 + 0x184)) - 10.0f;
            (*(f32 *)((u8 *)temp_r3 + 0x184)) = temp_f0;
            if ((temp_f0 <= 0.0f)) {
                (*(f32 *)((u8 *)temp_r3 + 0x184)) = (f32) 0.0f;
            }
        }
        temp_r3_3 = fn_8009F844(0xB1);
        if ((temp_r3_3 != NULL) && ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0x144)) < 0)) {
            (*(s32 *)((u8 *)temp_r3_3 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)temp_r3_3 + 0x7A8)) | 0x80000000);
        }
        return;
    }
}
