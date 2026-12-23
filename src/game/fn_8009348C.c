#include "game.h"

void *fn_800C503C(s32, s32, s32, s32);

void fn_8009348C(void *arg0) {
    f32 var_f0;
    void *temp_r3;

    temp_r3 = fn_800C503C(0x104, 0, (*(s32 *)((u8 *)arg0 + 0x84)), 0);
    if (temp_r3 != NULL) {
        (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 0x2000);
        (*(f32 *)((u8 *)temp_r3 + 0x44)) = (f32) 40.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x48)) = (f32) -30.0f;
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 2) {
            var_f0 = 20.0f;
        } else {
            var_f0 = 5.0f;
        }
        (*(f32 *)((u8 *)temp_r3 + 0x238)) = var_f0;
        __asm__ volatile("" ::: "memory");
        (*(u8 *)((u8 *)temp_r3 + 0x10B)) = 8;
        (*(u16 *)((u8 *)temp_r3 + 0xD4)) = -1;
    }
    (*(s32 *)((u8 *)arg0 + 0xFE0)) = temp_r3;
    (*(u8 *)((u8 *)arg0 + 0x7D0)) = 1;
}
