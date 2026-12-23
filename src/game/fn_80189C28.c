#include "game.h"

void fn_8019CEA4(void *entity);
void *memset(void *dst, int value, u32 size);

void fn_80189C28(void *arg) {
    register u8 *list __asm__("r29") = (u8 *)arg;
    register u8 *entity __asm__("r31");
    register u8 *cursor __asm__("r8");
    register u32 first_end __asm__("r0");
    register s32 index __asm__("r30");
    register s32 first_count __asm__("r11");
    register s32 next_index __asm__("r0");
    register s32 loop_count __asm__("r9");
    u8 *base;
    u32 count;
    u32 flags;

    base = *(u8 **)((u8 *)lbl_803381B0 + 0x20);
    memset(base, 0, 0x4100);
    count = *(u32 *)((u8 *)lbl_803381B0 + 0x54);
    cursor = *(u8 **)((u8 *)lbl_803381B0 + 0x20);
    first_end = *(u32 *)((u8 *)lbl_803381B0 + 0x54) * 0x208;
    first_end = (u32)cursor + first_end;
    if ((u32)cursor < first_end) do {
        *(volatile s8 *)(cursor + 0xCF) = -1;
        cursor += 0x208;
    } while ((u32)cursor < (u32)(*(u8 **)((u8 *)lbl_803381B0 + 0x20) + *(u32 *)((u8 *)lbl_803381B0 + 0x54) * 0x208));
    flags = *(u32 *)((u8 *)lbl_803381B0 + 0x104);
    flags &= 0xFFFF7FFF;
    *(u32 *)((u8 *)lbl_803381B0 + 0x104) = flags;
    entity = *(u8 **)(list + 4);
    index = 0;
    first_count = *(s32 *)list;
    if (index < first_count) do {
        if (*(u32 *)(entity + 4) & 0x20) {
            flags = *(u32 *)((u8 *)lbl_803381B0 + 0xA70);
            flags |= 0x04000000;
            *(u32 *)((u8 *)lbl_803381B0 + 0xA70) = flags;
        }
        fn_8019CEA4(entity);
        entity += 0x10;
        next_index = index + 1;
        index = (s16)next_index;
        loop_count = *(s32 *)list;
    } while (index < loop_count);
}
