#include "game.h"

void *fn_800C503C(s32, s32, s32, s32);
void fn_800EA618(s32, s32, s32);

void fn_8004DE90(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;

    if ((void *) (*(s32 *)((u8 *)arg0 + 0xFE0)) == NULL) {
        temp_r3 = fn_800C503C(0x2F7, 3, (*(s32 *)((u8 *)arg0 + 0x84)), 3);
        if (temp_r3 != NULL) {
            fn_800EA618(temp_r3 + 0x258, arg0, 3);
            (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 0x100000 | 0x80);
            (*(f32 *)((u8 *)temp_r3 + 0x44)) = (f32) 120.0f;
            (*(f32 *)((u8 *)temp_r3 + 0x48)) = (f32) -25.0f;
            (*(f32 *)((u8 *)temp_r3 + 0x74)) = (f32) -0.29670596f;
            (*(f32 *)((u8 *)temp_r3 + 0x78)) = (f32) 0.0f;
            (*(f32 *)((u8 *)temp_r3 + 0xFC)) = (f32) 256.0f;
            (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 0.9f;
            (*(s32 *)((u8 *)arg0 + 0xFE0)) = temp_r3;
        }
        temp_r3_2 = fn_800C503C(0x2F7, 3, (*(s32 *)((u8 *)arg0 + 0x84)), 3);
        if (temp_r3_2 != NULL) {
            fn_800EA618(temp_r3_2 + 0x258, arg0, 3);
            (*(s32 *)((u8 *)temp_r3_2 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3_2 + 0xD0)) | 0x100000 | 0x80);
            (*(f32 *)((u8 *)temp_r3_2 + 0x44)) = (f32) 120.0f;
            (*(f32 *)((u8 *)temp_r3_2 + 0x48)) = (f32) -25.0f;
            (*(f32 *)((u8 *)temp_r3_2 + 0x74)) = (f32) 0.0f;
            (*(f32 *)((u8 *)temp_r3_2 + 0x78)) = (f32) 1.5707964f;
            (*(f32 *)((u8 *)temp_r3_2 + 0xFC)) = (f32) 256.0f;
            (*(s32 *)((u8 *)arg0 + 0xFE4)) = temp_r3_2;
        }
        (*(f32 *)((u8 *)arg0 + 0x9D4)) = (f32) 1000.0f;
        (*(f32 *)((u8 *)arg0 + 0x9D8)) = (f32) 1.0f;
    }
}
