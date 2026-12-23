#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80124E84(void *);

void fn_80124DD8(u8 *stream)
{
    u16 block = AT(u16, stream, 0x90);
    u32 position;
    if ((s16)block == -1) return;
    position = AT(u32, AT(u8 *, stream, 0xC8), 0x1B2) - AT(u32, stream, 0x74);
    AT(u16, stream, 0x92) = block;
    AT(u32, stream, 0x7C) = position;
    AT(u16, stream, 0x90) = position / AT(u32, stream, 0x64);
    if (stream[0x27] & 1) {
        AT(u32, stream, 0x80) = position;
        return;
    }
    if ((s16)AT(u16, stream, 0x90) != (s16)block) fn_80124E84(stream);
    AT(u32, stream, 0x80) = AT(s16, stream, 0x94) * AT(u32, stream, 0x64)
                          + AT(u32, stream, 0x7C) % AT(u32, stream, 0x64);
}
