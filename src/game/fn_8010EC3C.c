#include "game.h"


void fn_8010EC3C(void *arg0, s32 arg1) {
    s8 temp_r9;
    void *temp_r10;

    temp_r10 = arg0 + 0x114;
    temp_r9 = arg1 & 1;
    (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 0x2000);
    if (temp_r9 != 0) {
        (*(u8 *)((u8 *)temp_r10 + 0x10)) = 1;
    } else {
        (*(u8 *)((u8 *)temp_r10 + 0x10)) = temp_r9;
    }
    if (arg1 & 0x80) {
        (*(u8 *)((u8 *)temp_r10 + 0x11)) = 1;
        (*(f32 *)((u8 *)arg0 + 0xA8)) = (f32) 32.0f;
        (*(f32 *)((u8 *)arg0 + 0xAC)) = (f32) 255.0f;
        (*(f32 *)((u8 *)arg0 + 0xB0)) = (f32) 32.0f;
    }
    (*(f32 *)((u8 *)temp_r10 + 0x4)) = (f32) (*(f32 *)((u8 *)arg0 + 0x40));
    (*(f32 *)((u8 *)temp_r10 + 0x8)) = (f32) (*(f32 *)((u8 *)arg0 + 0x44));
    (*(f32 *)((u8 *)temp_r10 + 0xC)) = (f32) (*(f32 *)((u8 *)arg0 + 0x48));
}
