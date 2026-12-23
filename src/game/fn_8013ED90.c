#include "game.h"

void *fn_8011C894(s32);

void fn_8013ED90(s32 arg0) {
    register s32 var_r0 asm("r0");
    void *temp_r3;
    void *temp_r3_10;
    void *temp_r3_11;
    void *temp_r3_12;
    void *temp_r3_13;
    void *temp_r3_14;
    void *temp_r3_15;
    void *temp_r3_16;
    void *temp_r3_17;
    void *temp_r3_18;
    void *temp_r3_19;
    void *temp_r3_20;
    void *temp_r3_21;
    void *temp_r3_22;
    void *temp_r3_23;
    void *temp_r3_24;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r3_9;
    register void *var_r9 asm("r9");

    if (arg0 == 1) {
        temp_r3 = fn_8011C894(0x120);
        (*(s32 *)((u8 *)temp_r3 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0x8C)) | 4);
        temp_r3_2 = fn_8011C894(0x121);
        (*(s32 *)((u8 *)temp_r3_2 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_2 + 0x8C)) | 4);
        temp_r3_3 = fn_8011C894(0x122);
        (*(s32 *)((u8 *)temp_r3_3 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_3 + 0x8C)) | 4);
        temp_r3_4 = fn_8011C894(0x123);
        (*(s32 *)((u8 *)temp_r3_4 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_4 + 0x8C)) | 4);
        temp_r3_5 = fn_8011C894(0x124);
        (*(s32 *)((u8 *)temp_r3_5 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_5 + 0x8C)) | 4);
        temp_r3_6 = fn_8011C894(0x125);
        (*(s32 *)((u8 *)temp_r3_6 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_6 + 0x8C)) | 4);
        temp_r3_7 = fn_8011C894(0x126);
        (*(s32 *)((u8 *)temp_r3_7 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_7 + 0x8C)) | 4);
        temp_r3_8 = fn_8011C894(0x127);
        (*(s32 *)((u8 *)temp_r3_8 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_8 + 0x8C)) | 4);
        temp_r3_9 = fn_8011C894(0x128);
        (*(s32 *)((u8 *)temp_r3_9 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_9 + 0x8C)) | 4);
        temp_r3_10 = fn_8011C894(0x129);
        (*(s32 *)((u8 *)temp_r3_10 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_10 + 0x8C)) | 4);
        temp_r3_11 = fn_8011C894(0x12A);
        (*(s32 *)((u8 *)temp_r3_11 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_11 + 0x8C)) | 4);
        temp_r3_12 = fn_8011C894(0x12B);
        (*(s32 *)((u8 *)temp_r3_12 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_12 + 0x8C)) | 4);
        var_r9 = fn_8011C894(0x12C);
        var_r0 = (*(s32 *)((u8 *)var_r9 + 0x8C)) | 4;
    } else {
        temp_r3_13 = fn_8011C894(0x120);
        (*(s32 *)((u8 *)temp_r3_13 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_13 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_14 = fn_8011C894(0x121);
        (*(s32 *)((u8 *)temp_r3_14 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_14 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_15 = fn_8011C894(0x122);
        (*(s32 *)((u8 *)temp_r3_15 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_15 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_16 = fn_8011C894(0x123);
        (*(s32 *)((u8 *)temp_r3_16 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_16 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_17 = fn_8011C894(0x124);
        (*(s32 *)((u8 *)temp_r3_17 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_17 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_18 = fn_8011C894(0x125);
        (*(s32 *)((u8 *)temp_r3_18 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_18 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_19 = fn_8011C894(0x126);
        (*(s32 *)((u8 *)temp_r3_19 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_19 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_20 = fn_8011C894(0x127);
        (*(s32 *)((u8 *)temp_r3_20 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_20 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_21 = fn_8011C894(0x128);
        (*(s32 *)((u8 *)temp_r3_21 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_21 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_22 = fn_8011C894(0x129);
        (*(s32 *)((u8 *)temp_r3_22 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_22 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_23 = fn_8011C894(0x12A);
        (*(s32 *)((u8 *)temp_r3_23 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_23 + 0x8C)) & 0xFFFFFFFB);
        temp_r3_24 = fn_8011C894(0x12B);
        (*(s32 *)((u8 *)temp_r3_24 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3_24 + 0x8C)) & 0xFFFFFFFB);
        var_r9 = fn_8011C894(0x12C);
        var_r0 = (*(s32 *)((u8 *)var_r9 + 0x8C)) & 0xFFFFFFFB;
    }
    (*(s32 *)((u8 *)var_r9 + 0x8C)) = var_r0;
}
