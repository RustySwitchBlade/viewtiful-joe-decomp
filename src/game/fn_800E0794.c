#include "game.h"
extern void *fn_8019CC28(void);
void *fn_800E0794(s32 value, f32 x, f32 y, f32 z, f32 w, f32 radius) {
    u8 *record;
    asm volatile("" : "+r"(value) : : "memory");
    record = (u8 *)fn_8019CC28();
    if (record == 0) return 0;
    *(f32 *)(record + 4) = x;
    *(u32 *)record = 1;
    *(f32 *)(record + 8) = y;
    *(f32 *)(record + 0xC) = z;
    *(f32 *)(record + 0x10) = w;
    *(f32 *)(record + 0x18) = radius;
    *(s32 *)(record + 0x24) = value;
    return record;
}
