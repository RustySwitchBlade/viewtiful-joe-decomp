#include "game.h"

extern u8 lbl_802DA3B4[];

void fn_80126740(void) {
    u32 group;
    u32 item;
    u32 byte;
    u8 *entry;
    volatile u8 *p;

    for (group = 0; group <= 1; group++) {
        for (item = 0; item <= 0x3F; item++) {
            entry = lbl_802DA3B4 + group * 0xA00 + item * 0x28;
            p = entry;
            for (byte = 0; byte < 0x28; byte++) {
                *p++ = 0;
            }
            *(u16 *)(entry + 2) = item;
        }
    }
}
