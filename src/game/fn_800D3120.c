#include "game.h"

void *fn_800C513C(s32, s32, s32);
void fn_800C52FC(s32, s32, s32, s32, s32, f32, f32, f32, f32);

void fn_800D3120(void *arg0) {
    void *temp_r3;

    (*(f32 *)((u8 *)arg0 + 0x44)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x44)) + 100.0f);
    temp_r3 = fn_800C513C(0x128, 0x34, arg0 + 0x40);
    if (temp_r3 != NULL) {
        (*(u16 *)((u8 *)temp_r3 + 0x120)) = 0;
        (*(s32 *)((u8 *)temp_r3 + 0xD0)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0xD0)) | 0x20);
        fn_800C52FC(temp_r3, 0x8000, 0xA0, 0x10, 0, 1.0f, 2.0f, 1.0f, 0.0f);
    }
}
