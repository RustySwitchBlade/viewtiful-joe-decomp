#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void OSReport(const char *, ...);

void fn_80121188(u8 *voice, u8 *data, s32 kind)
{
    if (kind == 0x80) {
        AT(u16, voice, 0x70) += AT(u16, data, 0x22);
    } else {
        AT(u16, voice, 0x72) = AT(u16, data, 0x24);
    }
    AT(s16, voice, 0x74) = AT(u16, voice, 0x70) + AT(u16, voice, 0x72);
    if (AT(s16, voice, 0x74) > 2400) {
        OSReport("OUT PITCH HIGH over : %d\n", AT(s16, voice, 0x74));
        AT(s16, voice, 0x74) = 2400;
    }
    if (AT(s16, voice, 0x74) < -2400) {
        OSReport("OUT PITCH LOW  over : %d\n", AT(s16, voice, 0x74));
        AT(s16, voice, 0x74) = -2400;
    }
    AT(u16, voice, 0xA) |= 0x10;
}
