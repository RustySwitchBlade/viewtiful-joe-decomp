#include "game.h"

extern void (*lbl_802495CC[])(void *);

void fn_80189D78(void) {
    u8 *game = (u8 *)lbl_803381B0;
    u8 *entity = *(u8 **)(game + 0x20);
    register u32 first_count __asm__("r9") = *(u32 *)(game + 0x54);
    u8 *initial_end = entity + first_count * 0x208;
    register u32 next_count __asm__("r11");
    register u8 *next_end __asm__("r9");

    if (entity < initial_end) do {
        u32 flags = *(u32 *)(game + 0xA70);
        if (flags & 0x04000000) {
            if ((*(u32 *)(entity + 0x8C) & 0x23) == 0x23) {
                u32 callback = *(u32 *)(entity + 0x200);
                lbl_802495CC[callback](entity);
            }
        } else if ((*(u32 *)(entity + 0x8C) & 3) == 3) {
            u32 callback = *(u32 *)(entity + 0x200);
            lbl_802495CC[callback](entity);
        }
        entity += 0x208;
        game = (u8 *)lbl_803381B0;
        next_count = *(u32 *)(game + 0x54);
        next_end = *(u8 **)(game + 0x20);
        next_end += next_count * 0x208;
    } while (entity < next_end);
}
