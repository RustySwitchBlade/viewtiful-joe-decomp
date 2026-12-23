#include "game.h"

void *fn_800C503C(s32, s32, s32, s32);
s32 fn_800E348C(s32, s32, s32, s32, s32);
void fn_800EA618(s32, s32, s32);
void fn_800FE8C0(s32, s32, s32);

void fn_8009CEDC(void *arg0) {
    void *temp_r3;
    void *temp_r3_2;

    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFEFF8FF) | 0x50);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        fn_800E348C(arg0, (void *)9, 0, 0x415, 0);
        temp_r3 = fn_800C503C(0x203, 1, (*(s32 *)((u8 *)arg0 + 0x84)), 1);
        if (temp_r3 != NULL) {
            fn_800EA618(temp_r3 + 0x258, arg0, -1);
            (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 0x4000);
            (*(s32 *)((u8 *)temp_r3 + 0x10C)) = 0x01040100;
            (*(f32 *)((u8 *)temp_r3 + 0x98)) = (f32) 2.8f;
            (*(f32 *)((u8 *)temp_r3 + 0xB4)) = (f32) 200.0f;
            (*(f32 *)((u8 *)temp_r3 + 0xC4)) = (f32) 0.96f;
            (*(u16 *)((u8 *)temp_r3 + 0xD4)) = -1;
        }
    } else {
        fn_800E348C(arg0, 0x14, 0, 0x411, 0);
        temp_r3_2 = fn_800C503C(0x203, 1, (*(s32 *)((u8 *)arg0 + 0x84)), 1);
        if (temp_r3_2 != NULL) {
            fn_800EA618(temp_r3_2 + 0x258, arg0, -1);
            (*(s32 *)((u8 *)temp_r3_2 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3_2 + 0xD0)) | 0x4000);
            (*(s32 *)((u8 *)temp_r3_2 + 0x10C)) = 0x01040100;
            (*(f32 *)((u8 *)temp_r3_2 + 0x98)) = (f32) 2.8f;
            (*(f32 *)((u8 *)temp_r3_2 + 0x7C)) = (f32) (((((*(f32 *)((u8 *)arg0 + 0x70)) * 180.0f) / 3.1415927f) - 90.0f) * 360.0f * 0.00024414063f);
            (*(f32 *)((u8 *)temp_r3_2 + 0xB4)) = (f32) 200.0f;
            (*(f32 *)((u8 *)temp_r3_2 + 0xC4)) = (f32) 0.96f;
            (*(u16 *)((u8 *)temp_r3_2 + 0xD4)) = -1;
        }
    }
    fn_800FE8C0(arg0, 1, 0);
}
