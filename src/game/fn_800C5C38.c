#include "game.h"


void fn_800C5C38(void *arg0) {
    s32 temp_r9;

    (*(f32 *)((u8 *)arg0 + 0xC4)) = (f32) 0.9f;
    temp_r9 = (*(s32 *)((u8 *)arg0 + 0x114)) & 2;
    (*(s32 *)((u8 *)arg0 + 0x10C)) = 0x01040100;
    (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) & 0xFFFFDFFF);
    if (temp_r9 == 0) {
        (*(u16 *)((u8 *)arg0 + 0xD4)) = temp_r9;
    }
    (*(u8 *)((u8 *)arg0 + 0xA4)) = 2;
    (*(f32 *)((u8 *)arg0 + 0x9C)) = (f32) 0.02f;
}
