#include "game.h"

s32 fn_8009F844(s32);
void fn_800E348C(s32, s32, s32, s32, s32);
f32 fn_8019D6A4(void);

void fn_8013BA08(void *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;

    if (fn_8009F844(0x49) != 0) {
        (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF);
        temp_f1 = (fn_8019D6A4() * 14.0f) - 5.0f;
        (*(f32 *)((u8 *)arg0 + 0x7BC)) = temp_f1;
        temp_f1_2 = (fn_8019D6A4() * 5.0f) + 6.0f;
        (*(f32 *)((u8 *)arg0 + 0x7C0)) = temp_f1_2;
        temp_f1_3 = (fn_8019D6A4() * 10.0f) - 5.0f;
        (*(f32 *)((u8 *)arg0 + 0x7B8)) = temp_f1_3;
        (*(f32 *)((u8 *)arg0 + 0x7AC)) = (f32) 0.0f;
        (*(f32 *)((u8 *)arg0 + 0x7B0)) = (f32) -700.0f;
        (*(f32 *)((u8 *)arg0 + 0x7B4)) = (f32) 4700.0f;
        fn_800E348C(arg0, 1, (*(u16 *)((u8 *)arg0 + 0x98)), 0x11, 6);
        (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
    }
}
