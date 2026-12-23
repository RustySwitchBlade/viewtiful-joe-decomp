#include "game.h"

typedef struct Stream {
    u16 active;
    u8 pad2[7];
    u8 kind;
    u8 padA[0x16];
    u32 value20;
    u8 pad24[3];
    u8 value27;
    u8 pad28[0x68];
    s16 block;
    u8 pad92[2];
    s16 value94;
} Stream;

void fn_80125724(Stream *stream);

/* Clears the request bit fn_8012468C tested, resets the block counters and starts the stream's voices. */
void fn_8012478C(Stream *stream)
{
    stream->value20 &= ~2;
    stream->block = 0;
    stream->value94 = 0;
    fn_80125724(stream);
    if (stream->value27 & 1) {
        stream->kind = 3;
    } else {
        stream->kind = 2;
    }
    stream->active |= 0x30;
}
