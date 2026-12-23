#include "game.h"

void fn_800F1D70(void *arg0) {
    (*(f32 *)((u8 *)lbl_803381B0 + 0x52424)) = (f32) (*(f32 *)((u8 *)arg0 + 0x64));
    (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
}
