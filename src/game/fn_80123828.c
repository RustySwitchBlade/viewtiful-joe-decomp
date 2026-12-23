#include "game.h"

typedef struct Track {
    u8 pad0[0x3174];
    u8 *cursor;
} Track;

/* Reads a variable-length number at the track's cursor: up to four bytes, seven bits each, high bit set to go on. */
u32 fn_80123828(Track *track)
{
    u32 value;
    u32 byte;

    value = *track->cursor++;
    if (value & 0x80) {
        value &= 0x7F;
        byte = *track->cursor++;
        value = (value << 7) | (byte & 0x7F);
        if (byte & 0x80) {
            byte = *track->cursor++;
            value = (value << 7) | (byte & 0x7F);
            if (byte & 0x80) {
                byte = *track->cursor++;
                value = (value << 7) | (byte & 0x7F);
            }
        }
    }
    return value;
}
