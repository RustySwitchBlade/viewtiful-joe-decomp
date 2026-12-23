#include "game.h"
extern u8 lbl_80263660[];
void* memset(void* ptr, int value, u32 size);
void fn_8000BF14(void) {
    memset(lbl_80263660, 0, 0xC);
    *(s8*)((u8*)lbl_803381B0 + 0xD8) = -1;
    *(s8*)((u8*)lbl_803381B0 + 0xD9) = -1;
}
