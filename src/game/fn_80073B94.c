#include "game.h"

void fn_800FE8C0(s32, s32, s32);
void fn_80129D10(s32, s32);

void fn_80073B94(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x92));
    switch ((s32) temp_r0) {
    case 0:
        fn_80129D10(1, 4);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 1:
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0x60)) + 2.0f;
        (*(f32 *)((u8 *)arg0 + 0x60)) = temp_f0;
        if (temp_f0 > ((*(f32 *)((u8 *)arg0 + 0x7AC)) + 50.0f)) {
            (*(u16 *)((u8 *)arg0 + 0x9C)) = 0x78;
            (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
            return;
        }
    case 2:
        return;
    case 3:
        fn_80129D10(1, 4);
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

    case 4:
        temp_f12 = (*(f32 *)((u8 *)arg0 + 0x7AC));
        temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0x60)) - 2.0f;
        (*(f32 *)((u8 *)arg0 + 0x60)) = temp_f0_2;
        if (temp_f0_2 < temp_f12) {
            (*(f32 *)((u8 *)arg0 + 0x60)) = temp_f12;
            (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFEF);
            fn_800FE8C0(arg0, 1, 3);
        }
        break;
    }
}
