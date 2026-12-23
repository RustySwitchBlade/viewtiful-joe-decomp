#include "game.h"


void fn_8019D8A4(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;

    if ((*(f32 *)((u8 *)arg0 + 0x0)) < 0.0f) {
        (*(f32 *)((u8 *)arg0 + 0x0)) = (f32) 0.0f;
    }
    temp_f0 = (f32) (f64) lbl_803381B0->viewportWidth;
    if ((*(f32 *)((u8 *)arg0 + 0x0)) > temp_f0) {
        (*(f32 *)((u8 *)arg0 + 0x0)) = temp_f0;
    }
    if ((*(f32 *)((u8 *)arg0 + 0x4)) < 0.0f) {
        (*(f32 *)((u8 *)arg0 + 0x4)) = (f32) 0.0f;
    }
    temp_f0_2 = (f32) (f64) lbl_803381B0->viewportHeight;
    if ((*(f32 *)((u8 *)arg0 + 0x4)) > temp_f0_2) {
        (*(f32 *)((u8 *)arg0 + 0x4)) = temp_f0_2;
    }
}
