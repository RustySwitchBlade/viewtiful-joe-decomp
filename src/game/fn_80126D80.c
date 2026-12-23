#include "game.h"

void fn_80126D80(void *context, void *state) {
    s32 type = (s8)*((u8 *)state + 4);
    u16 *value = *(u16 **)state;
    u16 result = *value;
    u16 mask = (u16)(-(s32)(type == 3) & 0x2000);

    if (type == 4) mask = 0x4000;
    if (type == 5) mask = 0x4000;
    if (type == 6) mask = 0x100;
    if (type == 7) mask = 1;
    if (*(u32 *)((u8 *)context + 0x44) & 3) result ^= mask;
    *value = result;
}
