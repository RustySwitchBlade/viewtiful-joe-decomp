#include "game.h"

void fn_8019CAC0(s32);

void fn_800A9EF4(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x10);
    (*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0xFE0)) + 0x10C)) = 0x01040100;
    (*(f32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0xFE0)) + 0xC4)) = (f32) 0.9f;
    if ((*(f32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0xFE0)) + 0xB4)) < 10.0f) {
        fn_8019CAC0((*(s32 *)((u8 *)arg0 + 0xFE0)));
        (*(s32 *)((u8 *)arg0 + 0xFE0)) = NULL;
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
    }
}
