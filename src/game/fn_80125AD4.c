#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_802D95C0[];
s32 fn_80125F9C(s32);

void fn_80125AD4(u8 *channel)
{
    u8 *sound = lbl_802D95C0;
    if (channel[8] == 1) {
        AT(s16, channel, 0x44) = AT(s16, sound, 0x30) / 127 * (AT(s16, sound, 0x38) >> 8);
    } else {
        AT(s16, channel, 0x44) = AT(s16, sound, 0x2E) / 127 * (AT(s16, sound, 0x36) >> 8);
    }
    AT(s16, channel, 0x44) = AT(s16, channel, 0x44) / 127 * (AT(s16, channel, 0x46) >> 8);
    AT(s32, channel, 0x34) = fn_80125F9C(AT(s16, channel, 0x44) >> 8);
}
