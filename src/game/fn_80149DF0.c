#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Switches { u8 pad0[0xAE8]; u32 bits[8]; } Switches;

void fn_80149DF0(u8 *entity)
{
    Switches *game = (Switches *)lbl_803381B0;
    u8 **parts = (u8 **)(entity + 0xD8);
    s16 i;
    for (i = 0; i <= 3; i++) {
        u8 *part = parts[i];
        s32 lit = 0;
        if (part != 0 && (part[0x94] == 0x1C || part[0x94] == 0x23)) {
            u8 n = part[0x95];
            if (game->bits[n >> 5] & (0x80000000 >> (part[0x95] & 31))) lit = 1;
            if (game->bits[(n + 1) >> 5] & (0x80000000 >> ((n + 1) & 31))) lit = 1;
            if (lit) {
                AT(u32, part, 0x8C) |= 4;
            } else {
                AT(u32, part, 0x8C) &= ~4;
            }
        }
    }
}
