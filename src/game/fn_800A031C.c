#include "game.h"

void *fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FEB8C[];
extern f32 lbl_801FEB90[];

void *fn_800A031C(s32 arg0, void *arg1, void *arg2, f32 farg0) {
    register void *temp_r11 asm("r11");
    void *temp_r3;

    temp_r3 = fn_8009F3C4(0, 0x6B707, arg0, 0, 0xFF, 0x202, 0xFF, 0, lbl_801FEB8C[0], (*(f32 *)((u8 *)arg1 + 0x0)), (*(f32 *)((u8 *)arg1 + 0x4)), (*(f32 *)((u8 *)arg1 + 0x8)));
    if (temp_r3 != NULL) {
        if ((farg0 <= lbl_801FEB8C[0])) {
            (*(f32 *)((u8 *)temp_r3 + 0xA8)) = (f32) lbl_801FEB90[0];
        } else {
            (*(f32 *)((u8 *)temp_r3 + 0xA8)) = farg0;
        }
        temp_r11 = temp_r3 + 0x7C4;
        {
            s32 x, y, z;
            x = *(s32 *)((u8 *)arg2 + 0x0);
            y = *(s32 *)((u8 *)arg2 + 0x4);
            z = *(s32 *)((u8 *)arg2 + 0x8);
            *(s32 *)((u8 *)temp_r3 + 0x7C4) = x;
            *(s32 *)((u8 *)temp_r11 + 0x4) = y;
            *(s32 *)((u8 *)temp_r11 + 0x8) = z;
        }
        (*(s32 *)((u8 *)temp_r3 + 0x8C)) = (s32) ((*(s32 *)((u8 *)temp_r3 + 0x8C)) & 0xFFFF0FFF);
        fn_800FE8C0(temp_r3, 1, 5);
        return temp_r3;
    }
    return NULL;
}
