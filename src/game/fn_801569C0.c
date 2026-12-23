#include "game.h"

void *fn_800F4A14(s32, s32);
void fn_8018B180(s32, s32);
extern f32 lbl_80209494[];

void fn_801569C0(void) {
    register u32 temp_r11 asm("r11");
    u32 *base;
    u32 word;
    register void *temp_r3 asm("r3");

    temp_r3 = fn_800F4A14(0x42, 0xD);
    if (lbl_802C6280.position184.z > (*(f32 *)((u8 *)temp_r3 + 0x18C))) {
        (*(u8 *)((u8 *)temp_r3 + 0x91)) = 1;
    }
    if (lbl_802C6280.position184.z < ((*(f32 *)((u8 *)temp_r3 + 0x18C)) - lbl_80209494[0])) {
        (*(u8 *)((u8 *)temp_r3 + 0x91)) = 4;
    }
    temp_r11 = (*(u8 *)((u8 *)temp_r3 + 0x95)) + 5;
    base = &lbl_803381B0->flagsA90;
    word = base[temp_r11 >> 5];
    if (word & (0x80000000U >> (temp_r11 & 0x1F))) {
        fn_8018B180(0x1FF, 1);
    }
}
