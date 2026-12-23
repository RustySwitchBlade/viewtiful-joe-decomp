#include "game.h"


u8 fn_800A3EB0(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;

    temp_f12 = lbl_803381B0->value52484;
    temp_f0 = (*(f32 *)((u8 *)arg0 + 0x1268)) - temp_f12;
    (*(f32 *)((u8 *)arg0 + 0x1268)) = temp_f0;
    if (temp_f0 < 0.0f) {
        (*(f32 *)((u8 *)arg0 + 0x1268)) = (f32) 0.0f;
        (*(u16 *)((u8 *)arg0 + 0x126C)) = 0;
    }
    temp_f0_2 = (*(f32 *)((u8 *)arg0 + 0x103C)) - temp_f12;
    (*(f32 *)((u8 *)arg0 + 0x103C)) = temp_f0_2;
    if (temp_f0_2 < 0.0f) {
        (*(f32 *)((u8 *)arg0 + 0x103C)) = (f32) 0.0f;
    }
    return (u8) (s32) (*(f32 *)((u8 *)arg0 + 0x103C));
}
