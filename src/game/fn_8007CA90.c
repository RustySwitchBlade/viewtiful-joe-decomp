#include "game.h"

void fn_80018CF0(s32, s32, s32);
void *fn_800C503C(s32, s32, s32, s32);

void fn_8007CA90(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_800C503C(0x22C, 1, (*(s32 *)((u8 *)arg0 + 0x84)), 8);
    if (temp_r3 != NULL) {
        (*(s32 *)((u8 *)temp_r3 + 0x10C)) = 0x01040100;
        (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 1.2f;
        (*(f32 *)((u8 *)temp_r3 + 0x9C)) = (f32) 0.1f;
        (*(u16 *)((u8 *)temp_r3 + 0xD4)) = -1;
    }
    temp_r3_2 = fn_800C503C(0x22C, 1, (*(s32 *)((u8 *)arg0 + 0x84)), 0xC);
    if (temp_r3_2 != NULL) {
        (*(s32 *)((u8 *)temp_r3_2 + 0x10C)) = 0x01040100;
        (*(f32 *)((u8 *)temp_r3_2 + 0x98)) = (f32) 1.2f;
        (*(f32 *)((u8 *)temp_r3_2 + 0x9C)) = (f32) 0.1f;
        (*(u16 *)((u8 *)temp_r3_2 + 0xD4)) = -1;
    }
    (*(u8 *)((u8 *)arg0 + 0x7D5)) = 0;
    fn_80018CF0(arg0, 0, 0);
    (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x17C)) & 0xFFFF3FFF);
}
