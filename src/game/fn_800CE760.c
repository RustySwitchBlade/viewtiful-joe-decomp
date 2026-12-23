#include "game.h"

extern f32 lbl_80200F38[];
extern f32 lbl_80200F3C[];

void fn_800CE760(void *arg0) {
    register u16 temp_r9 asm("r9");
    register u8 temp_r10 asm("r10");
    register void *temp_r11 asm("r11");

    temp_r10 = (*(u8 *)((u8 *)arg0 + 0xA6));
    temp_r11 = arg0 + 0x114;
    switch ((s32) temp_r10) {
    case 0:
        (*(f32 *)((u8 *)arg0 + 0x40)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x40)) - (*(f32 *)((u8 *)arg0 + 0x58)));
        temp_r9 = (*(u16 *)((u8 *)temp_r11 + 0x24)) - 1;
        (*(u16 *)((u8 *)temp_r11 + 0x24)) = temp_r9;
        if (temp_r9 & 0x8000) {
            (*(u8 *)((u8 *)arg0 + 0xA6)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xA6)) + 1);
            return;
        }
        return;
    case 1:
        if ((*(f32 *)((u8 *)arg0 + 0x40)) > (*(f32 *)((u8 *)temp_r11 + 0xC))) {
            (*(f32 *)((u8 *)arg0 + 0x58)) = (f32) ((*(f32 *)((u8 *)arg0 + 0x58)) - lbl_80200F38[0]);
        }
        if ((*(f32 *)((u8 *)arg0 + 0x58)) < lbl_80200F3C[0]) {
            (*(f32 *)((u8 *)arg0 + 0x58)) = (f32) lbl_80200F3C[0];

            (*(u8 *)((u8 *)arg0 + 0xA6)) = (u8) ((*(u8 *)((u8 *)arg0 + 0xA6)) + 1);
            return;
        }
        break;
    case 2:
        if (lbl_803381B0->flagsA8C & 0x800000) {
            { register u8 next asm("r0"); next = temp_r10 + 1; (*(u8 *)((u8 *)arg0 + 0xA6)) = next; }
            return;
        }
        break;
    }
}
