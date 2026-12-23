#include "game.h"

extern u8 lbl_80249A44[];
extern void *lbl_80249C74[];
void fn_800FE8C0(void *, s32, s32);

void fn_8018B868(void *object) {
    u8 *p = (u8 *)object;
    register u32 flagsA __asm__("r0");
    register u32 flagsB __asm__("r11");
    register void *child __asm__("r10");
    u32 mask;
    u32 index;
    void (*callback)(void *);
    if ((*(u32 *)(p + 0x790) & 0x10) == 0) return;
    if (*(u8 *)(p + 0x90) != 6 && *(u8 *)(p + 0x90) != 0) {
        fn_800FE8C0(object, 6, 0);
    }
    flagsA = *(u32 *)(p + 0x7A8);
    mask = 0xFFFF6FFF;
    flagsB = *(u32 *)(p + 0x8C);
    child = *(void **)(p + 0x774);
    flagsA = (flagsA | 0x10) & ~1U;
    flagsB = (flagsB & mask) | 0x10100000;
    *(u32 *)(p + 0x7A8) = flagsA;
    *(u32 *)(p + 0x8C) = flagsB;
    if (child != 0) *(u32 *)((u8 *)child + 0xD0) |= 0x1000;
    index = *(u8 *)(p + 0x105E) * 0x28;
    callback = (void (*)(void *))lbl_80249C74[lbl_80249A44[index]];
    callback(object);
}
