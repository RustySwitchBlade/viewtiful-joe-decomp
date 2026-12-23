#include "game.h"

void *fn_8011C894(s32);

void fn_8017D8EC(s32 arg0, s32 arg1) {
    register s32 var_r0 asm("r0");
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    register void *var_r9 asm("r9");

    if (arg1 == 1) {
        temp_r3 = fn_8011C894(3);
        (*(s32 *)((u8 *)temp_r3 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0x8C)) | 4);
        temp_r3_2 = fn_8011C894(4);
        (*(s32 *)((u8 *)temp_r3_2 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_2 + 0x8C)) | 4);
        temp_r3_3 = fn_8011C894(5);
        (*(s32 *)((u8 *)temp_r3_3 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_3 + 0x8C)) | 4);
        var_r9 = fn_8011C894(0x31);
        var_r0 = (*(s32 *)((u8 *)var_r9 + 0x8C)) | 4;
    } else {
        temp_r3_4 = fn_8011C894(3);
        (*(s32 *)((u8 *)temp_r3_4 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_4 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_5 = fn_8011C894(4);
        (*(s32 *)((u8 *)temp_r3_5 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_5 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_6 = fn_8011C894(5);
        (*(s32 *)((u8 *)temp_r3_6 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_6 + 0x8C)) & 0xFFFFFFFB);
        var_r9 = fn_8011C894(0x31);
        var_r0 = (*(s32 *)((u8 *)var_r9 + 0x8C)) & 0xFFFFFFFB;
    }
    (*(s32 *)((u8 *)var_r9 + 0x8C)) = var_r0;
}
