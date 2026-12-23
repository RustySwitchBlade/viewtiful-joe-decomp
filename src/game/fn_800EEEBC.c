#include "game.h"

void fn_8019C7CC(s32);
extern f32 lbl_802025C8[];

void fn_800EEEBC(void *arg0) {
    u16 temp_r11;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r0) {
    case 0:
        (*(u16 *)((u8 *)arg0 + 0x9E)) = (u16) temp_r0;
        return;
    case 1:
        temp_r11 = (*(u16 *)((u8 *)arg0 + 0x9E));
        (*(f32 *)((u8 *)arg0 + 0x74)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x74)) - lbl_802025C8[0]);
        (*(f32 *)((u8 *)arg0 + 0x60)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x60)) + (*(f32 *)((u8 *)arg0 + 0x7AC)));
        (*(f32 *)((u8 *)arg0 + 0x64)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x64)) + (*(f32 *)((u8 *)arg0 + 0x7B0)));
        (*(f32 *)((u8 *)arg0 + 0x68)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x68)) + (*(f32 *)((u8 *)arg0 + 0x7B4)));
        (*(u16 *)((u8 *)arg0 + 0x9E)) = (u16) (temp_r11 + 1);
        if ((s16) temp_r11 >= (s16) (*(s16 *)((u8 *)arg0 + 0x9C))) {
            fn_8019C7CC(arg0);
        }
        return;
    }
}
