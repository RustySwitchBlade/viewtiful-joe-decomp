#include "game.h"

void *fn_800C503C(s32, s32, s32, s32);
void fn_800EA618(s32, s32, s32);

void *fn_80109480(void *arg0, s32 arg1) {
    f32 var_f0;
    void *temp_r3;

    temp_r3 = fn_800C503C(0x12D, 0, (*(s32 *)((u8 *)arg0 + 0x84)), 1);
    if (temp_r3 != NULL) {
        fn_800EA618(temp_r3 + 0x258, arg0, -1);
        (*(s32 *)((u8 *)temp_r3 + 0x10C)) = 0x01040100;
        (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 0x80);
        if (arg1 != 0) {
            var_f0 = -100.0f;
        } else {
            var_f0 = 100.0f;
        }
        (*(f32 *)((u8 *)temp_r3 + 0x40)) = var_f0;
        __asm__ volatile("" ::: "memory");
        (*(f32 *)((u8 *)temp_r3 + 0x48)) = (f32) -135.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x74)) = (f32) 1.5707964f;
        (*(f32 *)((u8 *)temp_r3 + 0x94)) = (f32) 3.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 1.6f;
        (*(f32 *)((u8 *)temp_r3 + 0xC4)) = (f32) 0.93f;
        (*(u16 *)((u8 *)temp_r3 + 0xD4)) = -1;
    }
    return temp_r3;
}
