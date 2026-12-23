#include "game.h"

s32 fn_8019D630(void);

f32 fn_8019D704(void) {
    u32 bits;
    f32 value;
    bits = (u32)fn_8019D630() + ((u32)fn_8019D630() << 8) + (((u32)fn_8019D630() & 0x7F) << 16);
    bits += 0x3F800000;
    value = *(f32 *)&bits;
    return value + value - 3.0f;
}
