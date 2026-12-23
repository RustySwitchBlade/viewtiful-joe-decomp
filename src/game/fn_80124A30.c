#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 DVDReadAsyncPrio(void *, void *, s32, s32, void (*)(s32, void *), s32);
void fn_80124C60(s32, void *);

void fn_80124A30(u8 *s)
{
    u8 n = AT(u8, s, 0x98);
    if (n != 0 && AT(u8, s, 0x96) == 0 && (AT(u8, s, 0x9B) != 1 || AT(u8, s, 0x9C) == 0)) {
        AT(u8, s, 0x98) = n - 1;
        DVDReadAsyncPrio(s + 0xD0, AT(u8 *, s, 0x14) + AT(s8, s, 0x99) * AT(s32, s, 0x68), AT(s32, s, 0x68),
                         AT(s32, s, 0x54) + AT(s32, s, 0x58), fn_80124C60, 0);
        AT(u8, s, 0x96) = 1;
        if ((AT(u32, s, 0x58) += AT(u32, s, 0x68)) >= AT(u32, s, 0x5C)) {
            if (!(AT(u32, s, 0x1C) & 4)) {
                AT(u8, s, 0x97) = 1;
            } else {
                AT(u32, s, 0x58) = (AT(u32, s, 0x88) >> 1) / AT(u32, s, 0x60) * AT(u32, s, 0x68);
            }
        }
    }
}
