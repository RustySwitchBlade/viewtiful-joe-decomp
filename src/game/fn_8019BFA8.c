#include "game.h"

void OSReport(const char *format, ...);
extern char lbl_8020D730[];

void *fn_8019BFA8(void) {
    register u8 *game asm("r9") = (u8 *)lbl_803381B0;
    register s32 i asm("r10") = 0;
    register s32 count asm("r8") = *(s16 *)(game + 0x5E);
    u8 *entry;
    register u8 *savedGame asm("r7");
    register s32 next asm("r0");

    if (i >= count) goto fail;
    entry = *(u8 **)(game + 0x28);
    if (!(*(u32 *)entry & 1)) goto found;
    savedGame = game;
scan:
    next = i + 1;
    __asm__ volatile ("" : "+r" (next));
    i = (s16)next;
    if (i >= count) goto fail;
    entry = *(u8 **)(savedGame + 0x28) + i * 0x44;
    if (*(u32 *)entry & 1) goto scan;
found:
    if (i >= count) goto fail;
    memset(entry, 0, 0x44);
    *(u32 *)entry = 1;
    return entry;
fail:
    OSReport(lbl_8020D730);
    return 0;
}
