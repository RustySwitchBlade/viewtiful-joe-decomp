#include "game.h"

void ARInit(void *, s32);
void ARQInit();
void fn_80122468(void);
void fn_80124320(s32, s32);
void fn_80125EE4(s32, s32);
extern u8 lbl_8030BAA0[];

void fn_801298D8(void) {
    ARInit(lbl_8030BAA0, 4);
    ARQInit();
    fn_80122468();
    fn_80124320(0, 0xD00000);
    fn_80124320(1, 0xD10000);
    fn_80124320(2, 0xD20000);
    fn_80124320(3, 0xD30000);
    fn_80125EE4(1, 0x78);
    fn_80125EE4(2, 0x78);
    fn_80125EE4(4, 0x78);
    fn_80125EE4(8, 0x78);
    fn_80125EE4(0x10, 0x78);
    fn_80125EE4(0x20, 0x78);
}
