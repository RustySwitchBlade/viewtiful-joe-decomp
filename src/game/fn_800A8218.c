#include "game.h"

s32 fn_800A2080(s32, s32);
void fn_800A82E8(s32);
void fn_80129D10(s32, s32);

void fn_800A8218(void *arg0) {
    s32 temp_r9;
    register u32 zero asm("r10") = 0;

    if ((s32) (*(s32 *)((u8 *)arg0 + 0xA18)) != (s32) (*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x1068)) + 0xA18))) {
        (*(u8 *)((u8 *)arg0 + 0x92)) = zero;
        __asm__ volatile("" ::: "memory");
        (*(u8 *)((u8 *)arg0 + 0x93)) = zero;
    }
    if ((s32) (*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x1068)) + 0xA18)) != 2) {
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x830)) != 0xFF) {
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFEF);
        }
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x20;
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = temp_r9;
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFEFFF);
        (*(f32 *)((u8 *)arg0 + 0x26C)) = (f32) 0.0f;
        fn_800A82E8(arg0);
    } else {
        fn_800A2080(arg0, 0);
        fn_80129D10(0, 0x70);
        (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) | 0x80000000);
    }
    (*(s32 *)((u8 *)arg0 + 0xA18)) = (s32) (*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x1068)) + 0xA18));
}
