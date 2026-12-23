#include "game.h"
s32 fn_801206C8(void);
s32 fn_8012A0C4(u16, s32);
s32 fn_80129D10(s32, s32);
void fn_8012A710(s32 *out, s32 value, s32 arg2, s32 arg3, s32 flags) {
    register s32 current __asm__("r3") = *out;
    if (current != 0 && fn_801206C8() != 0) return;
    value = (u16)value;
    if ((flags & 0x40) && fn_8012A0C4((u16)value, arg2) != 0) return;
    *out = fn_80129D10(value, arg2);
}
