#include "game.h"

s32 fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void *fn_8011C894(s32);
void fn_80154CAC(void);
void fn_8019CF9C(s32);

void fn_80154970(void *arg0) {
    s32 var_r0;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *var_r3;

    if (!((*(s32 *)((u8 *)lbl_803381B0 + 0x120)) & 0x4000)) {
        temp_r3 = fn_8011C894(0x194);
        if (temp_r3 != NULL) {
            (*(s32 *)((u8 *)temp_r3 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0x8C)) & 0xFFFFFFFB);
        }
        var_r3 = fn_8011C894(0x21C);
        if (var_r3 != NULL) {
            var_r0 = (*(s32 *)((u8 *)var_r3 + 0x8C)) & 0xFFFFFFFB;
            goto block_13;
        }
    } else {
        temp_r3_2 = fn_8011C894(0);
        if (temp_r3_2 != NULL) {
            (*(s32 *)((u8 *)temp_r3_2 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_2 + 0x8C)) & 0xFFFFFFFB);
        }
        temp_r3_3 = fn_8011C894(0x21B);
        if (temp_r3_3 != NULL) {
            (*(s32 *)((u8 *)temp_r3_3 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_3 + 0x8C)) & 0xFFFFFFFB);
        }
        temp_r3_4 = fn_8011C894(0x194);
        if (temp_r3_4 != NULL) {
            (*(s32 *)((u8 *)temp_r3_4 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_4 + 0x8C)) | 4);
        }
        var_r3 = fn_8011C894(0x21C);
        if (var_r3 != NULL) {
            var_r0 = (*(s32 *)((u8 *)var_r3 + 0x8C)) | 4;
block_13:
            (*(s32 *)((u8 *)var_r3 + 0x8C)) = var_r0;
        }
    }
    fn_800F47C8(-1, 0x47, 0xA3, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x144)) & 0x08000000) {
        (*(s32 *)((u8 *)lbl_803381B0 + 0x120)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0x120)) | 0x4000);
        fn_80154CAC();
    } else {
        (*(s32 *)((u8 *)arg0 + 0xD8)) = fn_800F47C8(-1, 0x40000007, 0x38, 0, 0xFF, -1.5707964f, 2021.0f, 200.0f, 3101.0f, 0x202, 0);
        (*(s32 *)((u8 *)arg0 + 0xDC)) = fn_800F47C8(-1, 0x40000007, 0x39, 0, 0xFF, -1.5707964f, 2021.0f, 200.0f, 2900.0f, 0x202, 0);
        (*(s32 *)((u8 *)arg0 + 0xE0)) = fn_800F47C8(-1, 0x47, 0xDE, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0);
    }
    if ((*(s32 *)((u8 *)lbl_803381B0 + 0x120)) & 0x4000) {
        fn_8019CF9C(arg0);
        return;
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
