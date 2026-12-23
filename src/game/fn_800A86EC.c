#include "game.h"

void fn_800AA2FC(s32, s32, s32);
extern f32 lbl_801FF108[];

void fn_800A86EC(void *arg0) {
    fn_800AA2FC(arg0, 1, 1);
    if ((*(f32 *)((u8 *)arg0 + 0xA4)) > lbl_801FF108[0]) {
        (*(u8 *)((u8 *)arg0 + 0x93)) = 0;
        (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);
    }
}
