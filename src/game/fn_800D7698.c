#include "game.h"
s16 fn_800D7698(s32 id) {
    register u8 *game __asm__("r9") = (u8 *)lbl_803381B0;
    register s32 count __asm__("r11") = *(s32 *)(game + 0x64);
    register u8 *current __asm__("r9") = *(u8 **)(game + 0x30);
    register u32 offset __asm__("r0") = count * 0x120;
    register u8 *end __asm__("r0") = current + offset;
    register u8 *limit __asm__("r11");
    if (current < end) {
        limit = end;
        do {
            if ((*(u32 *)(current + 0x8C) & 3) == 3 &&
                *(u8 *)(current + 0x94) == id &&
                (*(u32 *)(current + 0xBC) & 1) != 0)
                return *(s16 *)(current + 0xB4);
            current += 0x120;
        } while (current < limit);
    }
    return -1;
}
