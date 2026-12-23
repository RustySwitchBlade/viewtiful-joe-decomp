#include "types.h"
void fn_801A4D50(void *arg) {
    volatile u8 *p = (volatile u8 *)arg;
    volatile u8 *owner = (volatile u8 *)*(volatile u32 *)(p + 4);
    register u32 count __asm__("r3");
    volatile u16 *out = (volatile u16 *)*(volatile u32 *)(p + 0x3c);
    register volatile u8 *entry __asm__("r6");
    register u32 i __asm__("r11");
    register u32 nextIndex __asm__("r5");
    count = *(volatile u16 *)(owner + 0x1a);
    entry = (volatile u8 *)*(volatile u32 *)(owner + 0x1c);
    i = 0;
    while (i < count) {
        register u32 length __asm__("r9");
        register u32 tailLength __asm__("r0");
        register u32 savedLength __asm__("r10");
        register volatile u8 *start __asm__("r7");
        register volatile u8 *cursor __asm__("r11");
        register volatile u8 *initialEnd __asm__("r0");
        register volatile u8 *tailEnd __asm__("r9");
        nextIndex = i + 1;
        length = *(volatile u32 *)(entry + 0x18);
        start = entry + 0x20;
        initialEnd = start + length;
        cursor = start;
        __asm__ volatile("" : "+r"(cursor) : "r"(start));
        savedLength = length;
        if (start >= initialEnd || *start == 0) goto next_entry;
parse_group: {
            u32 n;
            u32 j;
            cursor++;
            n = *(volatile u16 *)cursor;
            cursor += 2;
            for (j = 0; j < n; j++) {
                u32 index = *(volatile u16 *)cursor;
                u16 value = *(volatile u16 *)(cursor + 2);
                out[index] = value;
                cursor += 6;
            }
        }
        tailLength = *(volatile u32 *)(entry + 0x18);
        tailEnd = start + tailLength;
        __asm__ volatile("" : "+r"(tailEnd) : "r"(tailLength));
        savedLength = tailLength;
        if (cursor < tailEnd && *cursor != 0) goto parse_group;
next_entry:
        entry = start + savedLength;
        i = nextIndex;
    }
}
