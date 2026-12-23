#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_802D95C0[];
s32 fn_80125F9C(s32);

void fn_80123938(u8 *channel)
{
    u8 *sound = lbl_802D95C0;
    if (channel[8] == 1) {
        AT(s16, channel, 0x14) = AT(s16, sound, 0x30) / 127 * (AT(s16, sound, 0x34) >> 8);
    } else {
        AT(s16, channel, 0x14) = AT(s16, sound, 0x2E) / 127 * (AT(s16, sound, 0x32) >> 8);
    }
    AT(s16, channel, 0x14) = AT(s16, channel, 0x14) / 127 * (AT(s16, channel, 0x16) >> 8);
    AT(s32, channel, 0x18) = fn_80125F9C(AT(s16, channel, 0x14) >> 8);
}
